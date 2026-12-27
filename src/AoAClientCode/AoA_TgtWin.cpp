// AoAClientCode\AoA_TgtWin.cpp: the target windows of the flight view.
// Placeholder names except where the header says otherwise.
#include "Str.hpp"
#include "WinTypes.hpp"
#include "GfxObj.hpp"
#include "AoA_TgtWin.hpp"
#include "AoAGame.h"
#include "PlayerLoginInfo.hpp"
#include "AoA_DispMgr.hpp"
#include "TargetWindow.hpp"
#pragma hdrstop
#include "Dx7Api.hpp"
#include "GdiFont.hpp"
#include "GfxTgtBracket.hpp"
#include "DataStream.hpp"
#include "Timer.hpp"
#line 18 "D:\\dv\\aoa\\src\\AoAClientCode\\AoA_TgtWin.cpp"

extern CTimer* g_pcTime;                                        // 0x5e350c
extern int g_iMissileLock;                                      // 0x6077cc how far the missile lock is, 0 to 15

#define TGTWIN_MAGIC    0x7873001d
#define TGTWIN_VERSION  0x10001

// FUNCTION: AOA_2_8_0 0x41a2f0
// ??0CAoATgtWin@@QAE@XZ
CAoATgtWin::CAoATgtWin()
{
    m_pcTarget = NULL;
    m_bCurrent = false;
    m_pcBracket = NULL;
    m_iWindow = 0;
    m_bNameDirty = false;
    m_bSystemDirty = false;
    m_bLockDirty = false;
    m_bBracketDirty = false;
    m_bShapeDirty = false;
    m_bDispositionDirty = false;
    m_bView = false;
    m_bViewDirty = false;
    m_dwViewCount = 0;
    m_pcImgView = NULL;
    m_pcImgFlat = NULL;
    m_iLockPercent = 0;
    m_iShape = 0;
    m_iDisposition = 0;
    SetFont(CStr("Tahoma"), 9, 5);
    GetFont()->SetBold(true);
    SetUnk5(false, false);
    m_sText.m_sColor.SetRGB(0x79, 0x6c, 0x59);
    m_sGrid.m_sColor.SetRGB(0x34, 0x33, 0x0a);
    m_sUnk940.m_sColor.SetRGB(0, 0xff, 0);
    m_sGraph.m_sColor.SetRGB(0xa2, 0xfa, 0xbb);
    m_sFocusGround.m_sColor.SetRGB(0x68, 0x74, 0x94);
    m_sFocusText.m_sColor.SetRGB(5, 0x42, 0x59);
    m_iGraphPos = 0;
    m_dwGraphTime = 0;
    m_dwGround = 0;

    m_cShapeList.SetText("ShapeSelDropList");
    AddChild(&m_cShapeList, false);
    m_cShapeList.SetNotify(this);
    m_cShapeList.SetCloseOnLeave(true);
    m_cShapeList.SetHoverItems(true);

    CStr cName((unsigned int)64);
    m_cBtns.SetSize(ceNumBtns);
    unsigned int uCount = m_cBtns.GetCount();
    for (unsigned int i = 0; i < uCount; i++)
    {
        cName.Format("TgtDispBtn%d", i);
        m_cBtns[i].SetText(cName);
        AddChild(&m_cBtns[i], false);
        m_cBtns[i].SetTag(i);
        m_cBtns[i].SetMode(false, true);
        m_cBtns[i].AddListener(this, this);
    }
    m_cBtns[0].SetHasHover(true);

    m_cColors.SetSize(ceNumColors);
    m_cColors[ceLockLine].m_sColor.SetRGB(0x6d, 0x6f, 0x73);
    m_cColors[ceBtnFace].m_sColor.SetRGB(0x20, 0x24, 0x30);
    m_cColors[ceBtnUp].m_sColor.SetRGB(0x2e, 0x36, 0x4a);
    m_cColors[ceLockFill].m_sColor.SetRGB(0x3b, 0x44, 0x5d);
    m_cColors[ceLockMark].m_sColor.SetRGB(0xa5, 0xa8, 0xae);
    m_cColors[ceLockEdge].m_sColor.SetRGB(0x8e, 0x7d, 0x5e);
    m_cColors[ceMark].m_sColor.SetRGB(0x77, 0x9e, 0x68);

    m_cLockSlider.SetText("TgtWinLockSetSlider");
    AddChild(&m_cLockSlider, false);
    m_cLockSlider.SetVertical(false);
    m_cLockSlider.SetNotify(this, this);
    m_cLockSlider.ClearBackColor();
    m_cLockSlider.SetVisibleParts(false, true, false);
    m_cLockSlider.Hide();
}

// SYNTHETIC: AOA_2_8_0 0x41a930
// ??_GCAoATgtWin@@UAEPAXI@Z
// FUNCTION: AOA_2_8_0 0x41a950
// ??1CAoATgtWin@@UAE@XZ
CAoATgtWin::~CAoATgtWin()
{
}

// FUNCTION: AOA_2_8_0 0x41ab20
// ?Enable@CAoATgtWin@@QAEX_N@Z
void CAoATgtWin::Enable(bool bOn)
{
    if (m_bView != bOn)
    {
        m_bView = bOn;
        m_bViewDirty = true;
        Invalidate();
    }
}

// FUNCTION: AOA_2_8_0 0x41ab50
// ?Write@CAoATgtWin@@UAEXAAVCDataStream@@@Z
void CAoATgtWin::Write(CDataStream& rcStream)
{
    CGfxWinBase::Write(rcStream);
    rcStream.Write((uint32)TGTWIN_MAGIC);
    rcStream.Write((uint32)TGTWIN_VERSION);
    rcStream.Write((uint32)m_bView);
}

// FUNCTION: AOA_2_8_0 0x41acd0
// ?Read@CAoATgtWin@@UAE_NAAVCDataStream@@@Z
bool CAoATgtWin::Read(CDataStream& rcStream)
{
    bool bRet = CGfxWinBase::Read(rcStream);
    if (rcStream.GetReadLeft() >= sizeof(uint32) && *(uint32*)rcStream.GetReadPtr(0) == TGTWIN_MAGIC)
    {
        rcStream.Skip(sizeof(uint32));
        uint32 uVer;
        rcStream.Read(uVer);
        if (uVer == TGTWIN_VERSION)
        {
            uint32 uView;
            rcStream.Read(uView);
            m_bView = uView != 0;
        }
    }
    return bRet;
}

// a frame's axes, copied out
static inline void GetRightAxis(const CFrame* pcFrame, CVector& rvVec) { rvVec.Set(pcFrame->m_vRight.x, pcFrame->m_vRight.y, pcFrame->m_vRight.z); }
static inline void GetUpAxis(const CFrame* pcFrame, CVector& rvVec) { rvVec.Set(pcFrame->m_vUp.x, pcFrame->m_vUp.y, pcFrame->m_vUp.z); }
static inline void GetDirAxis(const CFrame* pcFrame, CVector& rvVec) { rvVec.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z); }
static inline float Abs(float f) { return f > 0 ? f : -f; }
static inline bool IsZero(float f) { return f == 0; }
// how far away something of that size fills the view
static inline float GetViewDist(int iWidth, float fSize, float fHalf)
{
    float fTan = (float)tan(0.261799387799149f);
    return (iWidth >> 1) / fTan * fSize * 0.8f / fHalf;
}

// FUNCTION: AOA_2_8_0 0x41ae50
// ?UpdateView@CAoATgtWin@@QAEXXZ
// Looks along the way to the target, turned so that the own ship's up is up.
void CAoATgtWin::UpdateView()
{
    m_dwViewCount++;
    if (!m_bView || !m_pcTarget)
        return;
    CGfxObj* pcLabel = m_pcTarget->GetLabel();
    if (!pcLabel)
        return;
    CGfxObj* pcSelf = g_pcWorld->GetSelf()->GetLabel();
    if (!pcSelf)
        return;
    CVector vDir = (CVector&)pcLabel->m_vToItem;
    CVector vUp(0, 1.0f, 0);
    CVector vRight;
    float fDot = Abs(vUp.Dot(vDir));
    if (fDot > 0.7071f)
    {
        CFrame* pcFrame = pcSelf->m_cNode.GetMatrix();
        GetRightAxis(pcFrame, vRight);
        vUp = vDir;
        vUp.CrossWith(vRight);
        if (IsZero(vUp.x) && IsZero(vUp.y) && IsZero(vUp.z))
        {
            pcFrame = pcSelf->m_cNode.GetMatrix();
            CVector vAxis;
            GetDirAxis(pcFrame, vAxis);
            vUp = vDir;
            vUp.CrossWith(vAxis);
        }
        vUp.NormalizeLen();
        vRight = vUp;
        vRight.CrossWith(vDir);
        vRight.NormalizeLen();
    }
    else
    {
        CFrame* pcFrame = pcSelf->m_cNode.GetMatrix();
        GetUpAxis(pcFrame, vUp);
        vRight = vUp;
        vRight.CrossWith(vDir);
        if (IsZero(vRight.x) && IsZero(vRight.y) && IsZero(vRight.z))
        {
            pcFrame = pcSelf->m_cNode.GetMatrix();
            CVector vAxis;
            GetDirAxis(pcFrame, vAxis);
            vRight = vDir;
            vRight.CrossWith(vAxis);
        }
        vRight.NormalizeLen();
        vUp = vDir;
        vUp.CrossWith(vRight);
        vUp.NormalizeLen();
    }
    float fHalf = (float)(m_rcView.GetWidth() >> 1);
    float fDist = GetViewDist(m_rcView.GetWidth(), pcLabel->m_fRadius, fHalf);
    CVector vPos = (CVector&)pcLabel->m_cNode.m_cFrame.m_vPos;
    vPos -= fDist * vDir;
    m_bViewDirty = true;
    m_cView.SetAxes(vDir, vRight, vUp, &vPos);
}

// FUNCTION: AOA_2_8_0 0x41b390
// ?Unknown4@CAoATgtWin@@UAE_NXZ
bool CAoATgtWin::Unknown4()
{
    CDxSurface* pcImage = GetImage();
    m_dwGraphTime = 0;
    if (pcImage)
    {
        {
            POINT pt = { 0, 0 };
            pcImage->m_bOpaque = false;
            pcImage->Blit(m_pcSurface, &pt, NULL);
            pcImage->m_bOpaque = true;
        }

        // the grid under the graph, on the picture itself
        int iHeight = m_rcGraph.GetHeight();
        int iWidth = m_rcGraph.GetWidth();
        int iStep = iWidth / 10;
        int i;
        for (i = m_rcGraph.left + ((iWidth - iStep * 10) >> 1); i < m_rcGraph.right; i += iStep)
            pcImage->DrawVLine(i, m_rcGraph.top, iHeight, m_sGrid.m_dwPacked);
        iStep = iHeight / 6;
        for (i = m_rcGraph.top + ((iHeight - iStep * 6) >> 1); i < m_rcGraph.bottom; i += iStep)
            pcImage->DrawHLine(m_rcGraph.left, i, iWidth, m_sGrid.m_dwPacked);
    }
    else
        m_pcSurface->FillArea(0);
    m_bNameDirty = true;
    m_bSystemDirty = true;
    m_bLockDirty = true;
    m_bBracketDirty = true;
    m_bShapeDirty = true;
    m_bDispositionDirty = true;
    m_sTime.m_bDirty = true;
    m_sDistance.m_bDirty = true;
    m_sSpeed.m_bDirty = true;
    m_sClosing.m_bDirty = true;
    m_sDamage.m_bDirty = true;
    m_sBounty.m_bDirty = true;
    if (m_bView)
        m_bViewDirty = true;
    return true;
}

// FUNCTION: AOA_2_8_0 0x41b550
// ?OnChildHidden@CAoATgtWin@@UAEXPAVCGfxWinBase@@@Z
void CAoATgtWin::OnChildHidden(CGfxWinBase* pcChild)
{
    if (pcChild->GetTag() == m_cShapeList.GetTag())
    {
        SRect& rrc = m_cShapeList.m_rcWin;
        CDxSurface* pcImage = GetImage();
        pcImage->m_bOpaque = false;
        DrawPart(pcImage, rrc);
        pcImage->m_bOpaque = true;
        m_bShapeDirty = true;
    }
}

static inline RECT ToRect(const SRect& rs) { RECT r = { rs.left, rs.top, rs.right, rs.bottom }; return r; }

// the lock button is not pressed
static inline bool IsUp(CGfxWinBtn& rcBtn) { return !rcBtn.m_bDown; }

// FUNCTION: AOA_2_8_0 0x41b5d0
// ?ClearDirty@CAoATgtWin@@UAE_NXZ
bool CAoATgtWin::ClearDirty()
{
    if (!m_bDirty)
        return true;
    CDxSurface* pcImage = GetImage();
    if (m_bNameDirty)
    {
        SRect rc = m_rcName;
        rc.Inflate(4, 0);
        if (m_bFocused)
            m_pcSurface->Fill((RECT*)&rc, m_sFocusGround.m_dwPacked);
        else
            m_pcSurface->Fill((RECT*)&rc, 0);
        DrawPart(pcImage, rc);
    }
    if (m_bSystemDirty)
        m_pcSurface->Fill((RECT*)&m_rcSystem, 0);
    if (m_bDispositionDirty)
        m_pcSurface->Fill((RECT*)&m_rcDisposition, 0);
    if (m_sTime.m_bDirty)
        m_pcSurface->Fill((RECT*)&m_rcTime, 0);
    if (m_sDistance.m_bDirty)
        m_pcSurface->Fill((RECT*)&m_rcDistance, 0);
    if (m_sBounty.m_bDirty)
        m_pcSurface->Fill((RECT*)&m_rcBounty, 0);
    if (m_sSpeed.m_bDirty)
        m_pcSurface->Fill((RECT*)&m_rcSpeed, 0);
    if (m_sClosing.m_bDirty)
        m_pcSurface->Fill((RECT*)&m_rcClosing, 0);
    if (m_sDamage.m_bDirty)
        m_pcSurface->Fill((RECT*)&m_rcDamage, 0);
    if (m_bLockDirty)
    {
        SRect rc;
        rc.SetAll(47, 34, 72, 44);
        m_pcSurface->Fill((RECT*)&rc, 0);
        if (m_cBtns[0].m_bDown)
            DrawLock();
    }
    if (m_bShapeDirty && m_iDisposition)
    {
        m_pcSurface->BlendRect((RECT*)&m_rcShape, 0xa0a0a);
        int iX = (m_rcShape.GetWidth() >> 1) + m_rcShape.left;
        int iY = (m_rcShape.GetHeight() >> 1) + m_rcShape.top;
        if (m_iShape)
            g_cDispMgr.DrawMark(m_iShape, m_iDisposition, m_pcSurface, iX, iY);
    }
    DrawGraph();

    bool bText = m_sBounty.m_bDirty | m_bLockDirty | m_bSystemDirty | m_sDamage.m_bDirty | m_sDistance.m_bDirty |
        m_bNameDirty | m_sClosing.m_bDirty | m_sTime.m_bDirty | m_sSpeed.m_bDirty | m_bDispositionDirty;
    if (m_pcTarget && bText && m_pcTarget->GetLabel())
    {
        int iDisposition = m_pcTarget->GetWindowMode();
        DWORD dwColor = g_cDispMgr.m_cInfos.GetList()[m_pcTarget->GetWindowMode()].m_asColors[0].m_sColor.GetRef();
        CGfx50a250* pcFont = GetFont();
        HFONT hFont = pcFont->GetHandle();
        HDC hDC = m_pcSurface->GetDC();
        SetBkMode(hDC, TRANSPARENT);
        SelectObject(hDC, hFont);
        CStr cText((unsigned int)32);
        if (m_bNameDirty)
        {
            if (m_bFocused)
                SetTextColor(hDC, m_sFocusText.m_sColor.GetRef() & 0xffffff);
            else
                SetTextColor(hDC, m_sText.m_sColor.GetRef() & 0xffffff);
            RECT rcText = ToRect(m_rcName);
            DrawText(hDC, m_pcTarget->GetName(), strlen(m_pcTarget->GetName()), (RECT*)&rcText,
                DT_SINGLELINE | DT_CENTER);
            if (m_bFocused)
                SetTextColor(hDC, 0x3ff4ff);
            else
                SetTextColor(hDC, 0x54bdff);
            cText.Format("%d.", m_iWindow + 1);
            TextOut(hDC, m_rcName.left + 2, m_rcName.top, cText, cText.GetLength());
        }
        SetTextColor(hDC, m_sText.m_sColor.GetRef() & 0xffffff);
        if (m_bSystemDirty && IsUp(m_cBtns[0]))
            TextOut(hDC, m_rcSystem.left, m_rcSystem.top, m_cSystem, m_cSystem.GetLength());
        if (m_bLockDirty)
        {
            if (m_cBtns[0].m_bDown)
            {
                int iPos = m_cLockSlider.m_iPos;
                cText.Format("%d", iPos);
                TextOut(hDC, m_rcLock.right + 6, m_rcLock.top - 4, cText, cText.GetLength());
            }
            else
            {
                cText.Format("%3d", m_iLockPercent);
                TextOut(hDC, m_rcSystem.left, m_rcSystem.bottom + 3, cText, cText.GetLength());
            }
        }
        if (m_sTime.m_bDirty)
            TextOut(hDC, m_sTime.m_iX, m_rcTime.top - 1, m_sTime.m_cText, m_sTime.m_cText.GetLength());
        if (m_sSpeed.m_bDirty)
            TextOut(hDC, m_sSpeed.m_iX, m_rcSpeed.top - 1, m_sSpeed.m_cText, m_sSpeed.m_cText.GetLength());
        if (m_sClosing.m_bDirty)
            TextOut(hDC, m_sClosing.m_iX, m_rcClosing.top - 1, m_sClosing.m_cText, m_sClosing.m_cText.GetLength());
        if (m_sDistance.m_bDirty)
            TextOut(hDC, m_rcDistance.left + 2, m_rcDistance.top - 3, m_sDistance.m_cText,
                m_sDistance.m_cText.GetLength());
        if (m_sDamage.m_bDirty)
            TextOut(hDC, m_rcDamage.left + 2, m_rcDamage.top - 1, m_sDamage.m_cText, m_sDamage.m_cText.GetLength());
        if (m_sBounty.m_bDirty)
            TextOut(hDC, m_rcBounty.left + 2, m_rcBounty.top - 1, m_sBounty.m_cText, m_sBounty.m_cText.GetLength());
        if (m_bDispositionDirty)
        {
            const char* pcName = g_cDispMgr.m_cInfos[iDisposition].m_acKey;
            SetTextColor(hDC, dwColor & 0xffffff);
            int iX = m_rcDisposition.left;
            if (GetFont()->m_aiCharWidth[*pcName] < 8)
                iX++;
            TextOut(hDC, iX, m_rcDisposition.top - 1, pcName, 1);
        }
        m_pcSurface->ReleaseDC(hDC);
    }
    if (m_cShapeList.m_bVisible && (m_sTime.m_bDirty || m_sDistance.m_bDirty || m_sSpeed.m_bDirty || m_sClosing.m_bDirty))
        m_cShapeList.Invalidate();
    m_bNameDirty = false;
    m_bSystemDirty = false;
    m_bLockDirty = false;
    m_bShapeDirty = false;
    m_bDispositionDirty = false;
    m_sTime.SetDirty(false);
    m_sDistance.SetDirty(false);
    m_sSpeed.SetDirty(false);
    m_sClosing.SetDirty(false);
    m_sDamage.SetDirty(false);
    m_sBounty.SetDirty(false);
    m_bBracketDirty = false;
    m_bDirty = true;
    return true;
}

// FUNCTION: AOA_2_8_0 0x41bf10
// ?DrawGraph@CAoATgtWin@@QAEXXZ
// Three times a second another point of the target's shields and damage.
void CAoATgtWin::DrawGraph()
{
    if (!m_pcSurface)
        return;
    DWORD dwNow = g_pcTime->GetNow();
    if (dwNow < m_dwGraphTime)
        return;
    m_dwGraphTime = dwNow + 350;
    CDxSurface* pcImage = GetImage();
    pcImage->m_bOpaque = false;
    {
        POINT pt;
        SetPoint(pt, m_rcGraph.left, m_rcGraph.top);
        pcImage->Blit(m_pcSurface, &pt, (SRect*)&m_rcGraph);
    }
    pcImage->m_bOpaque = true;
    if (!m_pcTarget || !m_pcTarget->GetSystems()->FindByName("Shield"))
        return;

    DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[m_pcTarget->GetWindowMode()].m_asColors[0].m_dwPacked;
    int iMax = (int)m_pcTarget->GetSystems()->FindByName("Shield")->GetMax();
    int iHeight = m_rcGraph.GetHeight() - 1;
    int iShields = m_pcTarget->GetShields();
    int iDamage = m_pcTarget->GetDamageLevel();
    if (iShields > iMax)
        iShields = iMax;
    if (iDamage > 100)
        iDamage = 100;
    m_aiShields[m_iGraphPos] = m_rcGraph.bottom - (iShields * iHeight + (iMax >> 1)) / iMax;
    m_aiDamage[m_iGraphPos] = m_rcGraph.bottom - (iDamage * iHeight + 50) / 100;
    int iWidth = m_rcGraph.GetWidth();
    int iX = m_rcGraph.left;
    for (int i = m_iGraphPos - iWidth + 1; i <= m_iGraphPos; iX++, i++)
    {
        m_pcSurface->DrawPixel(iX, m_aiDamage[i], m_sGraph.m_dwPacked);
        m_pcSurface->DrawVLine(iX, m_aiDamage[i - 1], m_aiDamage[i] - m_aiDamage[i - 1], m_sGraph.m_dwPacked);
        m_pcSurface->DrawPixel(iX, m_aiShields[i], dwColor);
        m_pcSurface->DrawVLine(iX, m_aiShields[i - 1], m_aiShields[i] - m_aiShields[i - 1], dwColor);
    }
    m_iGraphPos++;
    if (m_iGraphPos >= (int)m_aiShields.GetCount())
    {
        // go on with the second half as the first
        m_iGraphPos = iWidth;
        memcpy(&m_aiShields[0], &m_aiShields[iWidth], iWidth * sizeof(int));
        memcpy(&m_aiDamage[0], &m_aiDamage[iWidth], iWidth * sizeof(int));
    }
}

// FUNCTION: AOA_2_8_0 0x41c1b0
// ?DrawLock@CAoATgtWin@@QAEXXZ
void CAoATgtWin::DrawLock()
{
    SRect rc = m_rcLock;
    rc.Inflate(3, 1);
    rc.right += 30;
    m_pcSurface->Fill((RECT*)&rc, 0);
    m_pcSurface->DrawVLine(m_rcLock.left, m_rcLock.top, 4, m_cColors[ceLockEdge].m_dwPacked);
    DWORD dwColor = m_cColors[ceBtnUp].m_dwPacked;
    m_pcSurface->DrawVLine(m_rcLock.right, m_rcLock.top, 4, dwColor);
    int iX = m_rcLock.left + 1;
    m_pcSurface->DrawHLine(iX, m_rcLock.top, m_rcLock.GetRange() - 1, dwColor);
    m_pcSurface->DrawHLine(iX, m_rcLock.top + 3, m_rcLock.GetRange() - 1, dwColor);
    m_pcSurface->DrawHLine(iX, m_rcLock.top + 1, m_rcLock.GetRange() - 1, m_cColors[ceLockFill].m_dwPacked);
    m_pcSurface->DrawHLine(iX, m_rcLock.top + 2, m_rcLock.GetRange() - 1, m_cColors[ceLockFill].m_dwPacked);
    int iPos = m_rcLock.GetRange() * m_iLockPercent / 100 + iX - 1;
    m_pcSurface->DrawPixel(iPos, m_rcLock.top, m_cColors[ceLockLine].m_dwPacked);
    m_pcSurface->DrawPixel(iPos, m_rcLock.top + 3, m_cColors[ceLockLine].m_dwPacked);
    m_pcSurface->DrawVLine(iPos, m_rcLock.top + 1, 2, m_cColors[ceLockMark].m_dwPacked);
    m_pcSurface->DrawHLine(iX, m_rcLock.top + 1, iPos - iX, m_cColors[ceLockLine].m_dwPacked);
    m_pcSurface->DrawHLine(iX, m_rcLock.top + 2, iPos - iX, m_cColors[ceLockLine].m_dwPacked);
}

// FUNCTION: AOA_2_8_0 0x41c3b0
// ?SetSize@CAoATgtWin@@UAE_NHH_N@Z
bool CAoATgtWin::SetSize(int iWidth, int iHeight, bool bRedraw)
{
    CDxSurface* pcImage = GetImage();
    if (pcImage && pcImage->m_bLocked)
    {
        iWidth = pcImage->GetSurfWidth();
        iHeight = pcImage->GetSurfHeight();
    }
    return CGfxWinBase::SetSize(iWidth, iHeight, bRedraw);
}

// Moves the four edges of a rect outwards (placeholder name).
static inline void Widen(SRect& rc, int iLeft, int iTop, int iRight, int iBottom)
{
    rc.left -= iLeft;
    rc.top -= iTop;
    rc.right += iRight;
    rc.bottom += iBottom;
}

// FUNCTION: AOA_2_8_0 0x41c410
// ?SetGfxEngine@CAoATgtWin@@UAEXPAX@Z
void CAoATgtWin::SetGfxEngine(void* pcGfxEngine)
{
    if (m_pcGfxEngine)
        return;
    CGfxWinBase::SetGfxEngine(pcGfxEngine);
    CDxImageMgr* pcImageMgr = ((CDx7Api*)pcGfxEngine)->GetImageMgr();
    DWORD uSurfaceID = pcImageMgr->LoadPicture("tdisp1.tga", 0, 1, 0);
#line 705
    AOA_ASSERT(uSurfaceID);
    m_pcImgFlat = pcImageMgr->GetSurface(uSurfaceID, NULL);
    uSurfaceID = pcImageMgr->LoadPicture("tdisp2.tga", 0, 1, 0);
#line 709
    AOA_ASSERT(uSurfaceID);
    m_pcImgView = pcImageMgr->GetSurface(uSurfaceID, NULL);
    SetSize(m_pcImgFlat->GetSurfWidth(), m_pcImgFlat->GetSurfHeight(), true);
    m_pcImgFlat->SetTransparencyColor(0, 0, 0);
    m_pcImgView->SetTransparencyColor(0, 0, 0);
    m_dwGround = m_pcImgFlat->PackColor(0x121212);

    m_rcName.SetPos(30, 4);
    m_rcName.SetSize(105, 12);
    m_rcShape.SetPos(144, 6);
    m_rcShape.SetSize(11, 9);
    m_rcDisposition.SetPos(163, 5);
    m_rcDisposition.SetSize(8, 11);
    m_rcGraph.SetPos(4, 20);
    m_rcGraph.SetSize(40, 28);
    m_aiShields.SetSize(m_rcGraph.GetWidth() * 2);
    m_aiDamage.SetSize(m_rcGraph.GetWidth() * 2);
    m_rcSystem.SetPos(50, 20);
    m_rcSystem.SetSize(78, 12);
    m_rcUnk800.SetPos(4, 77);
    m_rcUnk800.SetSize(14, 22);
    m_rcTime.SetPos(145, 28);
    m_rcTime.SetSize(28, 11);
    m_rcSpeed.SetPos(145, 47);
    m_rcSpeed.SetSize(31, 11);
    m_rcClosing.SetPos(145, 66);
    m_rcClosing.SetSize(30, 11);
    m_rcDistance.SetPos(130, 88);
    m_rcDistance.SetSize(52, 9);
    m_rcView.SetPos(51, 34);
    m_rcView.SetSize(76, 55);
    m_rcDamage.SetPos(9, 58);
    m_rcDamage.SetSize(27, 11);
    m_rcBounty.SetPos(6, 84);
    m_rcBounty.SetSize(36, 11);

    m_cShapeList.SetRect((RECT*)&m_rcShape);
    m_cShapeList.SetOpenRect(SRect(0, 0, m_rcShape.GetRange(), m_rcShape.GetHeight() - 1));
    m_cShapeList.AddItem(0xff, m_rcShape.GetHeight(), NULL);
    for (unsigned int i = 1; i < ceNumShapes; i++)
        m_cShapeList.AddItem(i, m_rcShape.GetHeight(), NULL);

    m_cBtns[0].SetScreenPos(128, 22, true);
    m_cBtns[0].SetSize(7, 8, true);
    m_cBtns[0].Show();
    m_rcLock.SetPos(52, 24);
    m_rcLock.SetSize(42, 7);
    SRect& rcLock = m_rcLock;
    SRect rc = rcLock;
    Widen(rc, 4, 3, 5, 3);
    rc.Offset(0, 3);
    GetLockSlider().SetMinThumb(11);
    GetLockSlider().SetRect((RECT*)&rc);
    GetLockSlider().SetRange(1, 100);
    GetLockSlider().SetPos(85, false);
}

// FUNCTION: AOA_2_8_0 0x41ca40
// ?Unknown33@CAoATgtWin@@UAEXK@Z
void CAoATgtWin::Unknown33(unsigned long dwArg)
{
    CDxSurface* pcSurface = (CDxSurface*)dwArg;
    CGfxWinBase::Unknown33(dwArg);
    pcSurface->PackColor(&m_sText);
    pcSurface->PackColor(&m_sGrid);
    pcSurface->PackColor(&m_sUnk940);
    pcSurface->PackColor(&m_sGraph);
    pcSurface->PackColor(&m_sFocusGround);
    pcSurface->PackColor(&m_sFocusText);
    unsigned int uCount = m_cColors.GetCount();
    for (unsigned int i = 0; i < uCount; i++)
        pcSurface->PackColor(&m_cColors[i]);
}

// FUNCTION: AOA_2_8_0 0x41cdb0
// ?SetLockPercent@CAoATgtWin@@QAEXH@Z
void CAoATgtWin::SetLockPercent(int iPercent)
{
    if (m_bCurrent)
    {
        int iMax = m_cLockSlider.m_iPos;
        if (iMax)
            g_iMissileLock = ((iPercent > iMax ? iMax : iPercent) * 15 + (iMax >> 1)) / iMax;
    }
    if (m_iLockPercent != iPercent)
    {
        m_iLockPercent = iPercent;
        m_bLockDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x41ce00
// ?SetTarget@CAoATgtWin@@QAEXPAVCGameShip@@_N@Z
void CAoATgtWin::SetTarget(CGameShip* pcTarget, bool bCurrent)
{
    m_bViewDirty = false;
    if (m_pcTarget && !pcTarget)
    {
        m_cSystem.Empty();
        m_bLockDirty = true;
        m_bSystemDirty = true;
        m_bBracketDirty = true;
        m_bShapeDirty = true;
        m_bDispositionDirty = true;
        m_sTime.Empty();
        m_sDistance.Empty();
        m_sSpeed.Empty();
        m_sClosing.Empty();
        m_sDamage.Empty();
        m_sBounty.Empty();
        m_iShape = 0;
        Invalidate();
    }
    if (!m_pcTarget && pcTarget)
        Invalidate();
    if (m_pcTarget != pcTarget)
    {
        m_pcTarget = pcTarget;
        int i;
        int iCount = m_aiShields.GetCount();
        for (i = 0; i < iCount; i++)
            m_aiShields[i] = m_rcGraph.bottom;
        iCount = m_aiDamage.GetCount();
        for (i = 0; i < iCount; i++)
            m_aiDamage[i] = m_rcGraph.bottom;
        m_bNameDirty = true;
        m_iGraphPos = m_rcGraph.right - m_rcGraph.left + 1;
    }
    if (m_bCurrent != bCurrent)
    {
        m_bCurrent = bCurrent;
        m_bNameDirty = true;
    }
    if (bCurrent && m_bVisible)
        Focus();
    if (!m_pcTarget)
        return;

    UpdateView();
    CStr cUnused;
    CGfxObj* pcLabel = m_pcTarget->GetLabel();
    if (!pcLabel)
        return;
    CShipSystem* pcSystem = g_pcWorld->GetArena()->GetWindow(m_iWindow)->GetSystem();
    if (pcSystem)
    {
        if (!(m_cSystem == pcSystem->m_cName))
        {
            m_cSystem = pcSystem->m_cName;
            m_bSystemDirty = true;
        }
    }
    else if (!(m_cSystem == *m_pcTarget->GetSystems()->GetTypeNamePtr()))
    {
        m_cSystem = *m_pcTarget->GetSystems()->GetTypeNamePtr();
        m_bSystemDirty = true;
    }
    if (m_iShape != m_pcTarget->m_iUnk1b4)
    {
        m_iShape = m_pcTarget->m_iUnk1b4;
        m_bShapeDirty = true;
    }
    if (m_pcTarget->m_iWindowMode != m_iDisposition)
    {
        m_iDisposition = m_pcTarget->m_iWindowMode;
        m_bNameDirty = true;
        m_bShapeDirty = true;
        m_bBracketDirty = true;
        m_bDispositionDirty = true;
    }

    CStr cText((unsigned int)64);
    float f = pcLabel->m_fTimeToMeet;
    m_sTime.m_iX = m_rcTime.left + 12;
    if (f < 9999.0f && f >= 0)
    {
        if (pcLabel->m_fRadius > pcLabel->m_fDist)
        {
            cText = "ins";
            m_sTime.MoveX(-3);
        }
        else
        {
            if (f <= 9.0f)
                cText.Format("%.1f", f);
            else
                cText.Format("%d", (int)f);
            if (cText.GetLength() > 2 && f > 9.0f)
                m_sTime.MoveX(-12);
        }
    }
    else
        cText = "---";
    if (!(m_sTime.m_cText == cText))
    {
        m_sTime.m_cText = cText;
        m_sTime.SetDirty(true);
    }

    f = pcLabel->m_fClosing / 10.0f;
    m_sSpeed.m_iX = m_rcSpeed.left + 9;
    if (f < 9999.0f && f > -9999.0f)
    {
        cText.Format("%d", (int)f);
        if (cText.GetLength() > 3)
            m_sSpeed.MoveX(-9);
    }
    else
    {
        if (f > 0)
            cText = ">";
        else
            cText = "<";
    }
    if (!(m_sSpeed.m_cText == cText))
    {
        m_sSpeed.m_cText = cText;
        m_sSpeed.SetDirty(true);
    }

    m_sClosing.m_iX = m_rcClosing.left + 2;
    f = pcLabel->m_fSpeed / 10.0f;
    if (f < 9999.0f)
        cText.Format("%d", (int)f);
    else
        cText = "na";
    if (!(m_sClosing.m_cText == cText))
    {
        m_sClosing.m_cText = cText;
        m_sClosing.SetDirty(true);
    }

    f = pcLabel->m_fEdgeDist;
    if (f <= 1e8f)
        cText.Format("%d", (int)f / 10);
    else
        cText = ">9999999";
    if (!(m_sDistance.m_cText == cText))
    {
        m_sDistance.m_cText = cText;
        m_sDistance.SetDirty(true);
    }

    cText.Format("%3d", (signed char)m_pcTarget->m_fUnk21c);
    if (!(m_sDamage.m_cText == cText))
    {
        m_sDamage.m_cText = cText;
        m_sDamage.SetDirty(true);
    }

    int iBounty = (int)m_pcTarget->m_fBounty;
    if (iBounty <= 99999)
        cText.Format("%5d", iBounty);
    else
        cText = " > ";
    if (!(m_sBounty.m_cText == cText))
    {
        m_sBounty.m_cText = cText;
        m_sBounty.SetDirty(true);
    }
}

// FUNCTION: AOA_2_8_0 0x41d680
// ?SetBracket@CAoATgtWin@@QAEXPAVCGfxTgtBracket@@@Z
void CAoATgtWin::SetBracket(CGfxTgtBracket* pcBracket)
{
    if (pcBracket != m_pcBracket)
    {
        m_pcBracket = pcBracket;
        m_bBracketDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x41d6a0
// ?Unfocus@CAoATgtWin@@UAEX_N@Z
void CAoATgtWin::Unfocus(bool bChildOnly)
{
    m_bCurrent = false;
    CGfxWinBase::Unfocus(bChildOnly);
}

void CAoATgtWin::OnHover(unsigned long dwTag, SDropItem* pcItem)
{
}

void CAoATgtWin::OnLeave(unsigned long dwTag, SDropItem* pcItem)
{
}

// FUNCTION: AOA_2_8_0 0x41d6c0
// ?OnDown@CAoATgtWin@@UAEXKPAUSDropItem@@@Z
void CAoATgtWin::OnDown(unsigned long dwTag, SDropItem* pcItem)
{
    if (pcItem->m_iIndex >= 1)
    {
        m_iShape = pcItem->m_dwData;
        if (m_pcTarget)
        {
            m_pcTarget->m_iUnk1b4 = m_iShape;
            if (m_pcTarget->Unknown3() && !g_pcWorld->m_bUnkddb00)
            {
                CGameSelf* pcSelf = (CGameSelf*)m_pcTarget;
                if (pcSelf->m_pPlayer)
                    g_cLoginInfo.StorePlayerBlipType(pcSelf->m_pPlayer->m_dwId, m_iShape);
            }
        }
        m_pcSurface->BlendRect((RECT*)&m_rcShape, 0xa0a0a);
        g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iWindowMode, m_pcSurface,
            (m_rcShape.GetWidth() >> 1) + m_rcShape.left, (m_rcShape.GetHeight() >> 1) + m_rcShape.top);
    }
}

void CAoATgtWin::OnUp(unsigned long dwTag, SDropItem* pcItem)
{
}

// FUNCTION: AOA_2_8_0 0x41d790
// ?OnDrawHover@CAoATgtWin@@UAEXKPAUSDropItem@@PAVCGfxWinPart@@@Z
void CAoATgtWin::OnDrawHover(unsigned long dwTag, SDropItem* pcItem, CGfxWinPart* pcSurface)
{
    if (m_pcTarget && pcItem->m_iIndex >= 1)
    {
        DWORD dwColor = g_cDispMgr.m_cInfos.m_pacList[m_pcTarget->m_iWindowMode].m_asColors[0].m_dwPacked;
        pcSurface->DrawVLine(pcItem->m_rc.left, pcItem->m_rc.top, pcItem->m_rc.bottom - pcItem->m_rc.top + 1, dwColor);
        pcSurface->DrawVLine(pcItem->m_rc.right, pcItem->m_rc.top, pcItem->m_rc.bottom - pcItem->m_rc.top + 1, dwColor);
        pcSurface->DrawPixel(pcItem->m_rc.left + 1, pcItem->m_rc.top, dwColor);
        pcSurface->DrawPixel(pcItem->m_rc.left + 1, pcItem->m_rc.bottom, dwColor);
        pcSurface->DrawPixel(pcItem->m_rc.right - 1, pcItem->m_rc.top, dwColor);
        pcSurface->DrawPixel(pcItem->m_rc.right - 1, pcItem->m_rc.bottom, dwColor);
        g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iWindowMode, pcSurface,
            (pcItem->m_rc.GetWidth() >> 1) + pcItem->m_rc.left, (pcItem->m_rc.GetHeight() >> 1) + pcItem->m_rc.top);
    }
}

// FUNCTION: AOA_2_8_0 0x41d880
// ?OnDrawDown@CAoATgtWin@@UAEXKPAUSDropItem@@PAVCGfxWinPart@@@Z
void CAoATgtWin::OnDrawDown(unsigned long dwTag, SDropItem* pcItem, CGfxWinPart* pcSurface)
{
    if (m_pcTarget && pcItem->m_iIndex >= 1)
    {
        pcSurface->Fill((RECT*)&pcItem->m_rc, m_sGrid.m_dwPacked);
        g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iWindowMode, pcSurface,
            (pcItem->m_rc.GetWidth() >> 1) + pcItem->m_rc.left, (pcItem->m_rc.GetHeight() >> 1) + pcItem->m_rc.top);
    }
}

// FUNCTION: AOA_2_8_0 0x41d900
// ?OnDrawUp@CAoATgtWin@@UAEXKPAUSDropItem@@PAVCGfxWinPart@@@Z
void CAoATgtWin::OnDrawUp(unsigned long dwTag, SDropItem* pcItem, CGfxWinPart* pcSurface)
{
    if (m_pcTarget && pcItem->m_iIndex >= 1)
    {
        pcSurface->BlendRect((RECT*)&pcItem->m_rc, 0xa0a0a);
        if (!pcItem->m_dwData)
            pcSurface->DrawHLineRGBA(pcItem->m_rc.left, pcItem->m_rc.top, pcItem->m_rc.GetWidth(), 0x808080);
        g_cDispMgr.DrawMark(pcItem->m_dwData, m_pcTarget->m_iWindowMode, pcSurface,
            (pcItem->m_rc.GetWidth() >> 1) + pcItem->m_rc.left, (pcItem->m_rc.GetHeight() >> 1) + pcItem->m_rc.top);
    }
}

// FUNCTION: AOA_2_8_0 0x41d9a0
// ?OnPress@CAoATgtWin@@UAEXK@Z
void CAoATgtWin::OnPress(unsigned long dwTag)
{
    if (dwTag == 0)
    {
        m_bLockDirty = true;
        m_cLockSlider.Show();
    }
}

// FUNCTION: AOA_2_8_0 0x41d9c0
// ?OnRelease@CAoATgtWin@@UAEXK@Z
void CAoATgtWin::OnRelease(unsigned long dwTag)
{
    if (dwTag == 0)
    {
        m_bLockDirty = true;
        m_cLockSlider.Hide();
    }
}

void CAoATgtWin::OnChange(unsigned long dwTag, int iPos)
{
}

// FUNCTION: AOA_2_8_0 0x41d9e0
// ?OnDrawState0@CAoATgtWin@@UAEXKPAVCGfxWinPart@@PAUtagRECT@@@Z
void CAoATgtWin::OnDrawState0(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    if (dwTag == 0)
    {
        // an arrow head to the left
        int iY = ((prcClient->bottom - prcClient->top + 1) >> 1) + prcClient->top;
        int iX = prcClient->left + 1;
        DWORD dwColor = m_cColors[ceBtnFace].m_dwPacked;
        pcSurface->DrawHLine(iX + 2, iY - 3, 3, dwColor);
        pcSurface->DrawHLine(iX + 1, iY - 2, 2, dwColor);
        pcSurface->DrawHLine(iX, iY - 1, 2, dwColor);
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawHLine(iX, iY + 1, 2, dwColor);
        pcSurface->DrawHLine(iX + 1, iY + 2, 2, dwColor);
        pcSurface->DrawHLine(iX + 2, iY + 3, 3, dwColor);
        pcSurface->DrawVLine(iX + 5, iY - 2, 5, dwColor);
        dwColor = m_cColors[ceLockLine].m_dwPacked;
        pcSurface->DrawHLine(iX + 3, iY - 2, 2, dwColor);
        pcSurface->DrawHLine(iX + 2, iY - 1, 3, dwColor);
        pcSurface->DrawHLine(iX + 1, iY, 4, dwColor);
        pcSurface->DrawHLine(iX + 2, iY + 1, 3, dwColor);
        pcSurface->DrawHLine(iX + 3, iY + 2, 2, dwColor);
    }
    else if (dwTag == m_cLockSlider.m_cThumb.GetTag())
    {
        int iX = ((prcClient->right - prcClient->left + 1) >> 1) + prcClient->left;
        DWORD dwColor = m_cColors[ceMark].m_dwPacked;
        pcSurface->DrawPixel(iX, prcClient->bottom - 7, dwColor);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom - 6, 3, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x41db90
// ?OnDrawState2@CAoATgtWin@@UAEXKPAVCGfxWinPart@@PAUtagRECT@@@Z
void CAoATgtWin::OnDrawState2(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    if (dwTag == 0)
    {
        int iY = ((prcClient->bottom - prcClient->top + 1) >> 1) + prcClient->top;
        int iX = prcClient->left + 1;
        DWORD dwColor = m_cColors[ceMark].m_dwPacked;
        pcSurface->DrawHLine(iX + 2, iY - 3, 3, dwColor);
        pcSurface->DrawHLine(iX + 1, iY - 2, 2, dwColor);
        pcSurface->DrawHLine(iX, iY - 1, 2, dwColor);
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawHLine(iX, iY + 1, 2, dwColor);
        pcSurface->DrawHLine(iX + 1, iY + 2, 2, dwColor);
        pcSurface->DrawHLine(iX + 2, iY + 3, 3, dwColor);
        pcSurface->DrawVLine(iX + 5, iY - 2, 5, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x41dc70
// ?OnDrawState1@CAoATgtWin@@UAEXKPAVCGfxWinPart@@PAUtagRECT@@@Z
void CAoATgtWin::OnDrawState1(unsigned long dwTag, CGfxWinPart* pcSurface, RECT* prcClient)
{
    if (dwTag == 0)
    {
        int iY = ((prcClient->bottom - prcClient->top + 1) >> 1) + prcClient->top;
        int iX = prcClient->left + 1;
        DWORD dwColor = m_cColors[ceBtnFace].m_dwPacked;
        pcSurface->DrawHLine(iX + 2, iY - 3, 3, dwColor);
        pcSurface->DrawHLine(iX + 1, iY - 2, 2, dwColor);
        pcSurface->DrawHLine(iX, iY - 1, 2, dwColor);
        pcSurface->DrawPixel(iX, iY, dwColor);
        pcSurface->DrawHLine(iX, iY + 1, 2, dwColor);
        pcSurface->DrawHLine(iX + 1, iY + 2, 2, dwColor);
        pcSurface->DrawHLine(iX + 2, iY + 3, 3, dwColor);
        pcSurface->DrawVLine(iX + 5, iY - 2, 5, dwColor);
        dwColor = m_cColors[ceBtnUp].m_dwPacked;
        pcSurface->DrawHLine(iX + 3, iY - 2, 2, dwColor);
        pcSurface->DrawHLine(iX + 2, iY - 1, 3, dwColor);
        pcSurface->DrawHLine(iX + 1, iY, 4, dwColor);
        pcSurface->DrawHLine(iX + 2, iY + 1, 3, dwColor);
        pcSurface->DrawHLine(iX + 3, iY + 2, 2, dwColor);
    }
    else if (dwTag == m_cLockSlider.m_cThumb.GetTag())
    {
        int iX = ((prcClient->right - prcClient->left + 1) >> 1) + prcClient->left;
        DWORD dwColor = m_cColors[ceMark].m_dwPacked;
        pcSurface->DrawPixel(iX, prcClient->bottom - 7, dwColor);
        pcSurface->DrawHLine(iX - 1, prcClient->bottom - 6, 3, dwColor);
    }
}

// FUNCTION: AOA_2_8_0 0x41de20
// ?GetViewRect@CAoATgtWin@@QAE?AUSRect@@XZ
SRect CAoATgtWin::GetViewRect()
{
    return m_rcView;
}

// Inline functions whose out-of-line copies ended up in this obj:
// FUNCTION: AOA_2_8_0 0x41de50
// ??D@YA?AVCVector@@MABV0@@Z
// FUNCTION: AOA_2_8_0 0x41de80
// ??ZCVector@@QAEAAV0@ABV0@@Z
// FUNCTION: AOA_2_8_0 0x41deb0
// ?Set@SRect@@QAEXHHHH@Z
// FUNCTION: AOA_2_8_0 0x41def0
// ?PackColor@CDxSurface@@QAEKPAUSGfxPackedColor@@@Z
// FUNCTION: AOA_2_8_0 0x41df90
// ?SetAxes@CMatrix@@QAEXABU_D3DVECTOR@@00PBU2@@Z
