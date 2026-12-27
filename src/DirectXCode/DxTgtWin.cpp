#line 2 "D:\\dv\\aoa\\src\\DirectXCode\\DxTgtWin.cpp"
// See DxTgtWin.hpp.
#include "Str.hpp"
#include "WinTypes.hpp"
#include <math.h>
#include "LogFile.hpp"
#include "AoAAssert.hpp"
#include "DataFile.hpp"
#include "DataStream.hpp"
#include "StrParser.hpp"
#include "Timer.hpp"
#include "Point.hpp"
#include "AoAGame.h"
#include "GfxObj.hpp"
#include "AoA_ShipSystem.hpp"
#include "AoA_SceneObj.hpp"
#include "AoA_DispMgr.hpp"
#include "TargetWindow.hpp"
#include "Dx3DSurface.hpp"
#include "DxErrorString.hpp"
#include "DxTgtWin.hpp"

extern CAoAGame* g_pcWorld;               // 0x5e34f4
extern CTimer* g_pcTime;                // 0x5e350c

#define TGTWIN_MAGIC    0x7873001d
#define TGTWIN_VERSION  0x10001
#define TEXTURE_SIZE    256
#define ICON_TEXTURE    "TgtIcons.tga"
#define ICON_COUNT      10
#define ICON_SIZE       10
#define FONT_SURFACE    3               // the font that the texture is made like

// GLOBAL: AOA_2_8_0 0x607c38
SDxFrameUse* CDxTgtWin::ms_psSkinTextureBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607c3c
SDxFrameUse* CDxTgtWin::ms_psIconBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607c40
SDxFrameUse* CDxTgtWin::ms_psBlankBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607c44
SDxFrameUse* CDxTgtWin::ms_psSelectedBlock = NULL;
// GLOBAL: AOA_2_8_0 0x607c48
SDxTexFrame* CDxTgtWin::ms_pcTexture = NULL;

// FUNCTION: AOA_2_8_0 0x559240
// ??1CDxTgtWinSet@@UAE@XZ
CDxTgtWinSet::~CDxTgtWinSet()
{
    CDxTgtWin::ms_psSkinTextureBlock = NULL;
    CDxTgtWin::ms_psIconBlock = NULL;
    CDxTgtWin::ms_psBlankBlock = NULL;
    CDxTgtWin::ms_psSelectedBlock = NULL;
    CDxTgtWin::ms_pcTexture = NULL;
}

// FUNCTION: AOA_2_8_0 0x5592c0
// ?Setup@CDxTgtWinSet@@UAEXXZ
void CDxTgtWinSet::Setup()
{
#line 64
    AOA_ASSERT(g_pcGfx && g_pcGfx->IsActive());
    CStr cName;
    for (unsigned int i = 0; i < WIN_COUNT; i++)
    {
        m_acWins[i].m_iWindow = i;
        cName.Format("DxTgtWin_%d", i + 1);
        m_acWins[i].SetName(cName);
        m_acWins[i].Setup(g_pcGfx);
        Add(&m_acWins[i], false);
    }
}

// FUNCTION: AOA_2_8_0 0x5593b0
// ?Update@CDxTgtWinSet@@UAEXXZ
void CDxTgtWinSet::Update()
{
    CArenaInfo* pcArena = g_pcWorld->m_pcArena;
    for (BYTE i = 0; i < WIN_COUNT; i++)
    {
        CGameShip* pcShip = pcArena->GetEntry(i);
        m_acWins[i].SetTarget(pcShip, (BYTE)pcArena->m_cWindow == i);
        m_acWins[i].Update();
        m_acWins[i].SetLockPercent((int)pcArena->GetPercentLock(i));
    }
}

// FUNCTION: AOA_2_8_0 0x559420
// ?Draw@CDxTgtWinSet@@UAEXXZ
void CDxTgtWinSet::Draw()
{
    CDxRenderStates& rcRenderStates = g_pcGfx->m_c3DSurface.m_cRenderStates;
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, FALSE);
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, FALSE);
    CDxStageStates& rcStageStates = g_pcGfx->m_c3DSurface.m_cStageStates;
    rcStageStates.Set(0, D3DTSS_MINFILTER, D3DTFN_LINEAR);
    rcStageStates.Set(0, D3DTSS_MAGFILTER, D3DTFG_LINEAR);
    rcStageStates.Set(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    rcStageStates.Set(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    rcStageStates.Set(0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    rcStageStates.Set(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    DrawOverlays();
    rcRenderStates.Set(D3DRENDERSTATE_ZENABLE, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_CLIPPING, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_LIGHTING, TRUE);
    rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, FALSE);
}

// FUNCTION: AOA_2_8_0 0x559500
// ?RemoveShip@CDxTgtWinSet@@QAEXPAVCGameShip@@@Z
void CDxTgtWinSet::RemoveShip(CGameShip* pcShip)
{
    for (int i = 0; i < WIN_COUNT; i++)
        if (m_acWins[i].m_pcTarget == pcShip)
            m_acWins[i].SetTarget(NULL, false);
}

// FUNCTION: AOA_2_8_0 0x559540
// ?UpdateShip@CDxTgtWinSet@@QAEXPAVCGameShip@@@Z
void CDxTgtWinSet::UpdateShip(CGameShip* pcShip)
{
    for (int i = 0; i < WIN_COUNT; i++)
        if (m_acWins[i].m_pcTarget == pcShip)
            m_acWins[i].Update();
}

// FUNCTION: AOA_2_8_0 0x559570
// ??0CDxTgtWin@@QAE@XZ
// SYNTHETIC: AOA_2_8_0 0x559870
// ??_GCDxTgtWin@@UAEPAXI@Z
CDxTgtWin::CDxTgtWin() : CGfxWin(NULL)
{
    SetName("DxTgtWin");
    SetUnk5b(false, false);
    SetCanActivate(true);
    m_bDirty = true;
    m_pcTarget = NULL;
    m_bLoadSize = false;
    m_bCurrent = false;
    m_iWindow = 0;
    m_bShapeDirty = false;
    m_bView = true;
    m_bViewDirty = false;
    m_dwViewCount = 0;
    m_iSkinBlock = 0;
    m_iTitleBlock = 0;
    m_pcGraphBlock = NULL;
    m_iLockPercent = 0;
    m_iShape = 0;
    m_iDisposition = 0;
    m_sTextColor.m_sColor.SetRGB(0x79, 0x6c, 0x59);
    m_sGridColor.m_sColor.SetRGB(0x34, 0x33, 0x0a);
    m_sLineColor.m_sColor.SetRGB(0, 0xff, 0);
    m_sDamageColor.m_sColor.SetRGB(0xa2, 0xfa, 0xbb);
    m_sSelBackColor.m_sColor.Set(0x68, 0x74, 0x94, 0xff);
    m_sTitleColor.m_sColor.SetRGB(0x05, 0x42, 0x59);
    m_cBlock.Setup(true, true, false, 1);
    m_cTexts.SetSize(ceTextCount);
    m_iGraphPos = 0;
    m_dwGraphTime = 0;
    Show(true);
    MoveTo(100, 100);
    Attach(this);
    AddChild(&m_cShapeList, false);
    m_cShapeList.AddListener(this);
}

// FUNCTION: AOA_2_8_0 0x559890
// ??1CDxTgtWin@@UAE@XZ
CDxTgtWin::~CDxTgtWin()
{
}

// FUNCTION: AOA_2_8_0 0x559b00
// ?SetView@CDxTgtWin@@QAEX_N@Z
void CDxTgtWin::SetView(bool bView)
{
    if (m_bView != bView)
    {
        m_bView = bView;
        m_bViewDirty = true;
    }
}

// FUNCTION: AOA_2_8_0 0x559b20
// ?Write@CDxTgtWin@@UAEXPAVCDataStream@@@Z
void CDxTgtWin::Write(CDataStream* pcStream)
{
    CGfxWin::Write(pcStream);
    pcStream->Write((uint32)TGTWIN_MAGIC);
    pcStream->Write((uint32)TGTWIN_VERSION);
    pcStream->Write((uint32)m_bView);
}

// FUNCTION: AOA_2_8_0 0x559ca0
// ?Read@CDxTgtWin@@UAE_NPAVCDataStream@@_N@Z
bool CDxTgtWin::Read(CDataStream* pcStream, bool bSize)
{
    bool bRet = CGfxWin::Read(pcStream, bSize);
    if (pcStream->GetReadLeft() >= sizeof(uint32) && *(uint32*)pcStream->GetReadPtr(0) == TGTWIN_MAGIC)
    {
        pcStream->Skip(sizeof(uint32));
        uint32 uVer;
        pcStream->Read(uVer);
        if (uVer == TGTWIN_VERSION)
        {
            uint32 uView;
            pcStream->Read(uView);
            m_bView = uView != 0;
        }
    }
    return bRet;
}

// FUNCTION: AOA_2_8_0 0x559e30
// ?Update@CDxTgtWin@@UAEXXZ
void CDxTgtWin::Update()
{
    UpdateGraph();
    m_cShapeList.Update();
    CDxTextMgr* pcTextMgr = g_pcGfx->m_pTextMgr;
    for (unsigned int i = 0; i < m_cTexts.GetCount(); i++)
    {
        STgtText& rsText = m_cTexts[i];
        if (rsText.m_bDirty)
        {
            if (!rsText.m_cText.IsEmpty())
                pcTextMgr->DrawAligned(&rsText.m_cText, ms_pcTexture->m_pcSurface, *(RECT*)&rsText.psTexBlock->rcArea,
                    rsText.m_iFont, true, rsText.m_iAlign);
            else
                pcTextMgr->ClearTextSurface(ms_pcTexture->m_pcSurface, (RECT*)&rsText.psTexBlock->rcArea);
            rsText.m_bDirty = false;
        }
    }
}

// FUNCTION: AOA_2_8_0 0x559f10
// ?Draw@CDxTgtWin@@UAEXXZ
void CDxTgtWin::Draw()
{
    IDirect3DDevice7* piDevice = g_pcGfx->GetDev();
    g_pcGfx->m_c3DSurface.m_cRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
    ms_pcTexture->Select(0);
    m_cBlock.Draw(piDevice);
    m_cShapeList.Draw(piDevice);
}

// FUNCTION: AOA_2_8_0 0x559f60
// ?OnWinScreenMoved@CDxTgtWin@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxTgtWin::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
        Place(psScreen);
}

// FUNCTION: AOA_2_8_0 0x559f90
// ?OnWinSized@CDxTgtWin@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxTgtWin::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen)
{
    if (pcRef->m_iId == GetId())
        Place(psScreen);
}

// FUNCTION: AOA_2_8_0 0x559fc0
// ?OnWinActivate@CDxTgtWin@@UAEXPAUSWinRef@@_N@Z
void CDxTgtWin::OnWinActivate(SWinRef* pcRef, bool bOn)
{
    if (pcRef->m_iId == GetId() && g_pcWorld)
    {
        if (bOn)
            g_pcWorld->m_pcArena->m_cWindow = m_iWindow;
        if (g_pcWorld && m_bCurrent != bOn)
            SetCurrent(bOn);
    }
}

// FUNCTION: AOA_2_8_0 0x55a020
// ?OnSelect@CDxTgtWin@@UAEXHPAUSWinDropItem@@@Z
void CDxTgtWin::OnSelect(int iId, SWinDropItem* pcItem)
{
    if (iId == m_cShapeList.GetId() && m_pcTarget)
        m_pcTarget->m_iUnk1b4 = pcItem->m_dwData;
}

// puts rc where rcAt lies on the window's rect psScreen
static inline void PlaceIn(SRect& rc, const SRect* psScreen, const SRect& rcAt)
{
    rc.SetPosSize(psScreen->left + rcAt.left, psScreen->top + rcAt.top, rcAt.GetWidth(), rcAt.GetHeight());
}

// FUNCTION: AOA_2_8_0 0x55a050
// ?Place@CDxTgtWin@@QAEXPAUSRect@@@Z
void CDxTgtWin::Place(SRect* psScreen)
{
    SRect rc;
    rc.SetPosSize(psScreen->left + m_rcTitle.left, psScreen->top + m_rcTitle.top, m_rcTitle.GetWidth(),
        m_rcTitle.GetHeight());
    m_cBlock.SetRect(m_iTitleBlock, &rc);
    m_cBlock.SetRect(m_iSkinBlock, psScreen);
    rc.SetPosSize(psScreen->left + m_rcGraph.left, psScreen->top + m_rcGraph.top, m_rcGraph.GetWidth(),
        m_rcGraph.GetHeight());
    m_cBlock.SetRect(m_iGraphBlock, &rc);
    // the lower edge is slanted
    int iStride;
    float* pfVertices = m_cBlock.GetVertices(m_iGraphBlock, &iStride);
    pfVertices[iStride * 2] -= 5.0f;
    pfVertices[iStride * 3] -= 5.0f;
    for (unsigned int i = 0; i < m_cTexts.GetCount(); i++)
    {
        STgtText& rsText = m_cTexts[i];
        PlaceIn(rc, psScreen, rsText.m_sRect);
        m_cBlock.SetRect(rsText.m_iBlock, &rc);
    }
}

// FUNCTION: AOA_2_8_0 0x55a1f0
// ?Setup@CDxTgtWin@@QAEXPAVCDx7Api@@@Z
void CDxTgtWin::Setup(CDx7Api* pcGfx)
{
    SRect rcIcon;
    CDxImageMgr* pcImageMgr = g_pcGfx->m_pImageMgr;
    CDxSurface* pcFontSurface = pcImageMgr->GetSurface(g_pcGfx->m_pTextMgr->m_cFonts[FONT_SURFACE].m_dwSurface, NULL);
#line 359
    AOA_ASSERT(pcFontSurface);
    IDirectDrawSurface7* piLike = pcFontSurface->m_cSurfaceList[0].piDxSurface;
    if (!ms_pcTexture)
        ms_pcTexture = pcImageMgr->AllocCompatibleTexture(TEXTURE_SIZE, TEXTURE_SIZE, piLike);
    m_iTitleBlock = m_cBlock.AddRects(1, 0);
    m_rcTitle.SetPosSize(26, 4, 113, 12);
    m_iSkinBlock = m_cBlock.AddRects(2, 0);
    m_iGraphBlock = m_iSkinBlock + 1;
    for (unsigned int i = 0; i < m_cTexts.GetCount(); i++)
    {
        STgtText& rsText = m_cTexts[i];
        rsText.m_iBlock = m_cBlock.AddRects(1, 0);
        m_cBlock.SetColor(rsText.m_iBlock, (SWinColor*)&m_sTextColor.m_sColor);
        rsText.m_iFont = 3;
        switch (i)
        {
        case ceTextName:
            rsText.m_sRect.SetPosSize(30, 4, 105, 12);
            rsText.m_iFont = 2;
            rsText.m_iAlign = 2;
            break;
        case ceTextSystem:
            rsText.m_sRect.SetPosSize(50, 21, 78, 12);
            rsText.m_iFont = 2;
            break;
        case ceTextTime:
            rsText.m_sRect.SetPosSize(145, 28, 28, 11);
            break;
        case ceTextClosing:
            rsText.m_sRect.SetPosSize(145, 47, 31, 11);
            break;
        case ceTextSpeed:
            rsText.m_sRect.SetPosSize(145, 66, 30, 11);
            break;
        case ceTextDistance:
            rsText.m_sRect.SetPosSize(130, 85, 52, 9);
            break;
        case ceTextLock:
            rsText.m_sRect.SetPosSize(48, 35, 24, 10);
            break;
        case ceTextDamage:
            rsText.m_sRect.SetPosSize(9, 58, 27, 11);
            rsText.m_iAlign = 2;
            break;
        case ceTextBounty:
            rsText.m_sRect.SetPosSize(6, 84, 36, 11);
            rsText.m_iAlign = 2;
            break;
        case ceTextKey:
            rsText.m_sRect.SetPosSize(163, 5, 8, 11);
            rsText.m_iFont = 2;
            rsText.m_iAlign = 2;
            break;
        default:
            rsText.m_sRect.SetPosSize(0, 0, 5, 5);
            break;
        }
    }
    if (!ms_psBlankBlock)
    {
        ms_psBlankBlock = ms_pcTexture->Alloc(16, 16, 0);
        ms_pcTexture->m_pcSurface->BlendRect((RECT*)&ms_psBlankBlock->rcArea, 0xffffffff);
    }
    m_rcBlank = ms_psBlankBlock->rcArea;
    m_cShapeList.Setup(g_pcGfx, ms_pcTexture->m_dwHandle, &m_rcBlank, &SWinPoint(TEXTURE_SIZE, TEXTURE_SIZE));
    LoadConfig("tgtwin2.cfg");
    if (!ms_psIconBlock)
    {
        ms_psIconBlock = ms_pcTexture->Alloc(ICON_COUNT * ICON_SIZE, ICON_SIZE, 0);
        g_pcGfx->m_pImageMgr->LoadSurface(ICON_TEXTURE, false, piLike);
        CDxSurface* pcIconSrc = g_pcGfx->m_pImageMgr->GetSurface(0, ICON_TEXTURE);
#line 450
        AOA_ASSERT(pcIconSrc);
        SRect rcSrc(0, 0, ICON_COUNT * ICON_SIZE - 1, ICON_SIZE - 1);
        POINT pt;
        SetPoint(pt, ms_psIconBlock->rcArea.left, ms_psIconBlock->rcArea.top);
        pcIconSrc->Blit(ms_pcTexture->m_pcSurface, &pt, &rcSrc);
        if (!ms_psSelectedBlock)
        {
            ms_psSelectedBlock = ms_pcTexture->Alloc(32, 16, 0);
            rcIcon.SetPosSize(TEXTURE_SIZE - 32, 0, 32, 16);
            SetPoint(pt, ms_psSelectedBlock->rcArea.left, ms_psSelectedBlock->rcArea.top);
            pcIconSrc->Blit(ms_pcTexture->m_pcSurface, &pt, &rcIcon);
        }
    }
    m_cShapeList.SetDropHeight((m_cShapeList.m_pcDropTable->m_iRowGap + ICON_SIZE) * ICON_COUNT);
    m_cShapeList.m_pcDropTable->SetColumnIndent(0, 0);
    m_cShapeList.SetUnk119(true);
    rcIcon = ms_psIconBlock->rcArea;
    rcIcon.SetWidth(ICON_SIZE);
    for (unsigned int uIcon = 0; uIcon < ICON_COUNT; uIcon++)
    {
        SWinDropItem* pcItem = m_cShapeList.AddItem(uIcon + 1, ICON_SIZE, NULL);
        m_cShapeList.m_pcDropTable->SetCellImage(pcItem->m_uRow, 0, ms_pcTexture->m_dwHandle, &rcIcon,
            &SWinPoint(TEXTURE_SIZE, TEXTURE_SIZE));
        rcIcon.Offset(ICON_SIZE, 0);
    }
    m_cShapeList.Select(0, NULL);
    m_rcSelected = ms_psSelectedBlock->rcArea;
    m_cBlock.SetTex(m_iTitleBlock, &m_rcBlank, TEXTURE_SIZE, TEXTURE_SIZE);
    m_cBlock.SetColor(m_iTitleBlock, &SWinColor(0, 0, 0, 0xb1));
}

static inline SDxFont& GetFont(CDxTextMgr* pcTextMgr, int iFont) { return pcTextMgr->m_cFonts[iFont]; }
static inline DWORD GetFontSurface(const SDxFont& rsFont) { return rsFont.m_dwSurface; }

// A text as atoi takes it (placeholder name).
static inline const char* GetText(const CStr& rcText) { return rcText.Str(); }

// A rectangle as left, top, width and height, and a colour, from the words from
// iWord on (placeholder names). The operand order of all 14 rectangles depends
// on how many variables ReadRect takes, the calls behind them on its length.
static inline void ReadRect(CStrParser& rcParser, int iWord, SRect* psRect)
{
    CStr cText((unsigned int)64);
    {
        rcParser.GetWord(cText, iWord);
        psRect->left = (long)atoi(cText.Str());
    }
    {
        rcParser.GetWord(cText, iWord + 1);
        psRect->top = (long)atoi(cText.Str());
    }
    {
        rcParser.GetWord(cText, iWord + 2);
        psRect->SetWidth((long)atoi(cText.Str()));
    }
    {
        rcParser.GetWord(cText, iWord + 3);
        psRect->SetHeight((long)atoi(cText.Str()));
    }
}

static inline void ReadColor(CStrParser& rcParser, unsigned int uWord, SGfxColor* psColor)
{
    CStr cText((unsigned int)64);
    rcParser.GetWord(cText, uWord);
    psColor->m_ucRed = atoi(GetText(cText));
    rcParser.GetWord(cText, uWord + 1);
    psColor->m_ucGreen = atoi(GetText(cText));
    rcParser.GetWord(cText, uWord + 2);
    psColor->m_ucBlue = atoi(GetText(cText));
    rcParser.GetWord(cText, uWord + 3);
    psColor->m_ucAlpha = atoi(GetText(cText));
}

// FUNCTION: AOA_2_8_0 0x55a800
// ?LoadConfig@CDxTgtWin@@QAEXPBD@Z
void CDxTgtWin::LoadConfig(const char* pcFile)
{
    CDataFile cFile(pcFile, 9);
    if (cFile.m_bLoaded == false)
        return;
    CStrParser cParser;
    cParser.SetSeparators(" :,\t\n");
    cParser.SetText(cFile.GetText());
    unsigned int uCount = cParser.GetWordCount();
    CStr cWord((unsigned int)128);
    SRect rcTex;
    unsigned int i;
    for (i = 0; i < uCount; i++)
    {
        if (*cParser.GetWordStart(i) != '*')
            continue;
        if (cParser.CompareWord(i, 1, "Texture"))
        {
            cParser.GetWord(cWord, i + 1);
            LoadSkin(cWord);
        }
        else if (cParser.CompareWord(i, 1, "IconRect"))
            ReadRect(cParser, i + 1, &m_rcIcon);
        else if (cParser.CompareWord(i, 1, "GraphRect"))
            ReadRect(cParser, i + 1, &m_rcGraph);
        else if (cParser.CompareWord(i, 1, "ShipRect"))
            ReadRect(cParser, i + 1, &m_rcView);
        else if (cParser.CompareWord(i, 1, "NameRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextName].m_sRect);
        else if (cParser.CompareWord(i, 1, "NameBkRect"))
            ReadRect(cParser, i + 1, &m_rcTitle);
        else if (cParser.CompareWord(i, 1, "ShipNameRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextSystem].m_sRect);
        else if (cParser.CompareWord(i, 1, "EtiRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextTime].m_sRect);
        else if (cParser.CompareWord(i, 1, "CSRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextClosing].m_sRect);
        else if (cParser.CompareWord(i, 1, "SpeedRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextSpeed].m_sRect);
        else if (cParser.CompareWord(i, 1, "DistRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextDistance].m_sRect);
        else if (cParser.CompareWord(i, 1, "LockRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextLock].m_sRect);
        else if (cParser.CompareWord(i, 1, "ShiftRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextDamage].m_sRect);
        else if (cParser.CompareWord(i, 1, "BountyRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextBounty].m_sRect);
        else if (cParser.CompareWord(i, 1, "DispRect"))
            ReadRect(cParser, i + 1, &m_cTexts[ceTextKey].m_sRect);
        else if (cParser.CompareWord(i, 1, "TxtClr"))
            ReadColor(cParser, i + 1, &m_sTextColor.m_sColor);
        else if (cParser.CompareWord(i, 1, "GridClr"))
            ReadColor(cParser, i + 1, &m_sGridColor.m_sColor);
        else if (cParser.CompareWord(i, 1, "GraphLineClr"))
            ReadColor(cParser, i + 1, &m_sLineColor.m_sColor);
        else if (cParser.CompareWord(i, 1, "DamageClr"))
            ReadColor(cParser, i + 1, &m_sDamageColor.m_sColor);
        else if (cParser.CompareWord(i, 1, "PrimSelBkClr"))
            ReadColor(cParser, i + 1, &m_sSelBackColor.m_sColor);
        else if (cParser.CompareWord(i, 1, "PrimTitleClr"))
            ReadColor(cParser, i + 1, &m_sTitleColor.m_sColor);
    }

    uCount = m_rcGraph.GetWidth() * 2;
    m_aiShields.Remove(-1, -1);
    m_aiShields.Add(uCount, NULL);
    uCount = m_rcGraph.GetWidth() * 2;
    m_aiDamage.Remove(-1, -1);
    m_aiDamage.Add(uCount, NULL);
    if (ms_pcTexture)
    {
        if (m_pcGraphBlock != NULL)
            ms_pcTexture->FreeUse(m_pcGraphBlock->uId);
        for (i = 0; i < m_cTexts.GetCount(); i++)
            if (m_cTexts[i].psTexBlock)
                ms_pcTexture->FreeUse(m_cTexts[i].psTexBlock->uId);
    }
    CDxImageMgr* pcImageMgr = g_pcGfx->m_pImageMgr;
    CDxSurface* pcFontSurface = pcImageMgr->GetSurface(GetFontSurface(GetFont(g_pcGfx->GetTextMgr(), FONT_SURFACE)), NULL);
#line 611
    AOA_ASSERT(pcFontSurface);
    IDirectDrawSurface7* piLike;
    piLike = pcFontSurface->m_cSurfaceList[0].piDxSurface;
    if (ms_pcTexture == NULL)
        ms_pcTexture = pcImageMgr->AllocCompatibleTexture(TEXTURE_SIZE, TEXTURE_SIZE, piLike);
    m_cGraph.Free();
    m_cGraph.CreateLike(piLike, m_rcGraph.GetWidth(), m_rcGraph.GetHeight(), false, true);
    m_pcGraphBlock = ms_pcTexture->Alloc(m_rcGraph.GetWidth(), m_rcGraph.GetHeight(), 0);
#line 621
    AOA_ASSERT(m_pcGraphBlock);
    ms_pcTexture->m_pcSurface->BlendRect((RECT*)&m_pcGraphBlock->rcArea, 0xffffff00);
    rcTex.SetPosSize(m_pcGraphBlock->rcArea.left, m_pcGraphBlock->rcArea.top, m_rcGraph.GetWidth(), m_rcGraph.GetHeight());
    m_cBlock.SetTex(m_iGraphBlock, &rcTex, TEXTURE_SIZE, TEXTURE_SIZE);
    m_cGraph.PackColor(&m_sGridColor);
    m_cGraph.PackColor(&m_sLineColor);
    m_cGraph.PackColor(&m_sDamageColor);
    for (i = 0; i < m_cTexts.GetCount(); i++)
    {
        STgtText* psUpdateInfo = &m_cTexts[i];
        m_cBlock.SetColor(psUpdateInfo->m_iBlock, (SWinColor*)&m_sTextColor.m_sColor);
        psUpdateInfo->psTexBlock = ms_pcTexture->Alloc(psUpdateInfo->m_sRect.GetWidth(), psUpdateInfo->m_sRect.GetHeight(), 0);
#line 639
        AOA_ASSERT(psUpdateInfo->psTexBlock);
        rcTex.SetPosSize(psUpdateInfo->psTexBlock->rcArea.left, psUpdateInfo->psTexBlock->rcArea.top,
            psUpdateInfo->m_sRect.GetWidth(), psUpdateInfo->m_sRect.GetHeight());
        m_cBlock.SetTex(psUpdateInfo->m_iBlock, &rcTex, TEXTURE_SIZE, TEXTURE_SIZE);
        CStr cText("100");
        CDxSurface* pcSurface = ms_pcTexture->m_pcSurface;
        g_pcGfx->GetTextMgr()->DrawString(&cText, pcSurface,
            (RECT*)&psUpdateInfo->psTexBlock->rcArea, psUpdateInfo->m_iFont, 1);
    }
    m_cShapeList.SetRect(&m_rcIcon);
    SetSize(ms_psSkinTextureBlock->cPixelSize.cx, ms_psSkinTextureBlock->cPixelSize.cy);
}

// FUNCTION: AOA_2_8_0 0x55c350
// ?SetPosSize@SRect@@QAEXHHHH@Z

// FUNCTION: AOA_2_8_0 0x55c380
// ?LoadSkin@CDxTgtWin@@QAEXPBD@Z
void CDxTgtWin::LoadSkin(const char* pcFile)
{
    CDxSurface* pcTgtSurface = ms_pcTexture->m_pcSurface;
#line 654
    AOA_ASSERT(pcTgtSurface);
    CDxImageMgr* pcImageMgr = g_pcGfx->m_pImageMgr;
    IDirectDrawSurface7* piLike = pcTgtSurface->m_cSurfaceList[0].piDxSurface;
    DWORD uSkinImageID = pcImageMgr->LoadSurface(pcFile, false, piLike);
#line 658
    AOA_ASSERT(uSkinImageID);
    CDxSurface* pcSkinSurface = pcImageMgr->GetSurface(uSkinImageID, NULL);
#line 661
    AOA_ASSERT(pcSkinSurface);
    int iWidth = pcSkinSurface->GetSurfWidth();
    int iHeight = pcSkinSurface->GetSurfHeight();
    if (!ms_psSkinTextureBlock)
    {
        ms_psSkinTextureBlock = ms_pcTexture->Alloc(iWidth, iHeight, 0);
#line 669
        AOA_ASSERT(ms_psSkinTextureBlock);
    }
    SRect rcTex;
    rcTex.SetArea(ms_psSkinTextureBlock->rcArea.left, ms_psSkinTextureBlock->rcArea.top, iWidth, iHeight);
    if (m_iSkinBlock)
        m_cBlock.SetTex(m_iSkinBlock, &rcTex, pcTgtSurface->GetSurfWidth(), pcTgtSurface->GetSurfHeight());
    {
        POINT pt;
        SetPoint(pt, ms_psSkinTextureBlock->rcArea.left, ms_psSkinTextureBlock->rcArea.top);
        HRESULT hr = pcSkinSurface->Blit(pcTgtSurface, &pt, NULL);
        if (hr < 0)
            g_cLog.Printf("ERROR: Unable to load DxTgtWin skin image (%s)", DxErrorString(hr));
    }
}

// a frame's axes, copied out
static inline void GetRightAxis(const CFrame* pcFrame, CVector& rvVec) { rvVec.Set(pcFrame->m_vRight.x, pcFrame->m_vRight.y, pcFrame->m_vRight.z); }
static inline void GetUpAxis(const CFrame* pcFrame, CVector& rvVec) { rvVec.Set(pcFrame->m_vUp.x, pcFrame->m_vUp.y, pcFrame->m_vUp.z); }
static inline void GetDirAxis(const CFrame* pcFrame, CVector& rvVec) { rvVec.Set(pcFrame->m_vDir.x, pcFrame->m_vDir.y, pcFrame->m_vDir.z); }
static inline float Abs(float f) { return f > 0 ? f : -f; }
static inline bool IsZero(float f) { return f == 0; }

// FUNCTION: AOA_2_8_0 0x55c540
// ?UpdateView@CDxTgtWin@@QAEXXZ
// Looks along the way to the target, turned so that the own ship's up is up.
void CDxTgtWin::UpdateView()
{
    m_dwViewCount++;
    if (!m_bView || !m_pcTarget)
        return;
    CGfxObj* pcLabel = m_pcTarget ? m_pcTarget->GetLabel() : NULL;
    if (!pcLabel)
        return;
    CGfxObj* pcSelf = g_pcWorld->m_acSelf[0].GetLabel();
    CVector vDir = pcLabel->m_vToItem;
    CVector vUp(0, 1.0f, 0);
    CVector vRight;
    if (Abs(vUp.Dot(vDir)) > 0.7071f)
    {
        CMatrix* pcFrame = pcSelf->m_cNode.GetMatrix();
        GetRightAxis(pcFrame, vRight);
        vUp = vDir;
        vUp.CrossWith(vRight);
        if (IsZero(vUp.x) && IsZero(vUp.y) && IsZero(vUp.z))
        {
            CVector vAxis;
            GetDirAxis(pcSelf->m_cNode.GetMatrix(), vAxis);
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
        CMatrix* pcFrame = pcSelf->m_cNode.GetMatrix();
        GetUpAxis(pcFrame, vUp);
        vRight = vUp;
        vRight.CrossWith(vDir);
        if (IsZero(vRight.x) && IsZero(vRight.y) && IsZero(vRight.z))
        {
            CVector vAxis;
            GetDirAxis(pcSelf->m_cNode.GetMatrix(), vAxis);
            vRight = vDir;
            vRight.CrossWith(vAxis);
        }
        vRight.NormalizeLen();
        vUp = vDir;
        vUp.CrossWith(vRight);
        vUp.NormalizeLen();
    }
    float fTan = (float)tan(0.261799387799149f);
    float fHalf = (float)(m_rcView.GetWidth() >> 1);
    float fDist = (m_rcView.GetWidth() >> 1) / fTan * pcLabel->m_fRadius * 0.8f / fHalf;
    CVector vPos = (CVector&)pcLabel->m_cNode.m_cFrame.m_vPos;
    vPos -= fDist * vDir;
    m_bViewDirty = true;
    m_cView.SetAxes(vDir, vRight, vUp, &vPos);
}

// FUNCTION: AOA_2_8_0 0x55ca70
// ?UpdateGraph@CDxTgtWin@@QAEXXZ
// Three times a second another point of the target's shields and damage.
void CDxTgtWin::UpdateGraph()
{
    DWORD dwNow = g_pcTime->GetNow();
    if (dwNow < m_dwGraphTime)
        return;
    m_dwGraphTime = dwNow + 350;
    m_cGraph.FillArea(0);
    if (m_pcTarget && m_pcTarget->GetSystems()->FindByName("Shield"))
    {
        DWORD dwColor = m_cGraph.PackColor(g_cDispMgr.m_cInfos[m_pcTarget->m_iWindowMode].m_asColors[0].m_sColor.GetARGB());
        int iMax = (int)m_pcTarget->GetSystems()->FindByName("Shield")->GetMax();
        int iHeight = m_rcGraph.GetHeight() - 1;
        int iShields = m_pcTarget->GetShields();
        int iDamage = m_pcTarget->GetDamageLevel();
        if (iShields > iMax)
            iShields = iMax;
        if (iDamage > 100)
            iDamage = 100;
        m_aiShields[m_iGraphPos] = iHeight - (iShields * iHeight + (iMax >> 1)) / iMax;
        m_aiDamage[m_iGraphPos] = iHeight - (iDamage * iHeight + 50) / 100;
        int iWidth = m_rcGraph.GetWidth();
        int iX = 0;
        for (int i = m_iGraphPos - iWidth + 1; i <= m_iGraphPos; iX++, i++)
        {
            m_cGraph.DrawPixel(iX, m_aiDamage[i], m_sDamageColor.m_dwPacked);
            m_cGraph.DrawVLine(iX, m_aiDamage[i - 1], m_aiDamage[i] - m_aiDamage[i - 1], m_sDamageColor.m_dwPacked);
            m_cGraph.DrawPixel(iX, m_aiShields[i], dwColor);
            m_cGraph.DrawVLine(iX, m_aiShields[i - 1], m_aiShields[i] - m_aiShields[i - 1], dwColor);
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
    POINT pt;
    SetPoint(pt, m_pcGraphBlock->rcArea.left, m_pcGraphBlock->rcArea.top);
    CDxSurface* pcSurface = ms_pcTexture->m_pcSurface;
    HRESULT hr = m_cGraph.Blit(pcSurface, &pt, NULL);
    if (hr < 0)
        g_cLog.Printf("ERROR: Unable to copy shield composition image to DxTgtWin (%s)", DxErrorString(hr));
}

// FUNCTION: AOA_2_8_0 0x55cda0
// ?SetLockPercent@CDxTgtWin@@QAEXH@Z
void CDxTgtWin::SetLockPercent(int iPercent)
{
    if (m_iLockPercent != iPercent)
    {
        CStr cText;
        cText.Format("%d", iPercent);
        m_cTexts[ceTextLock].SetText(cText);
    }
}

// FUNCTION: AOA_2_8_0 0x55ce90
// ?SetCurrent@CDxTgtWin@@QAEX_N@Z
void CDxTgtWin::SetCurrent(bool bCurrent)
{
    if (m_bCurrent == bCurrent || m_cTexts.GetCount() == 0)
        return;
    m_bCurrent = bCurrent;
    m_cTexts[ceTextName].m_bDirty = true;
    if (bCurrent)
    {
        SDispInfo* psInfo = &g_cDispMgr.m_cInfos[m_iDisposition];
        m_cBlock.SetTex(m_iTitleBlock, &m_rcSelected, TEXTURE_SIZE, TEXTURE_SIZE);
        m_cBlock.SetColor(m_iTitleBlock, &SWinColor(0x52, 0x5b, 0x75));
        m_cBlock.SetColor(m_cTexts[ceTextName].m_iBlock, (SWinColor*)&psInfo->m_asColors[0].m_sColor);
    }
    else
    {
        m_cBlock.SetTex(m_iTitleBlock, &m_rcBlank, TEXTURE_SIZE, TEXTURE_SIZE);
        m_cBlock.SetColor(m_iTitleBlock, &SWinColor(0, 0, 0, 0xb1));
        m_cBlock.SetColor(m_cTexts[ceTextName].m_iBlock, (SWinColor*)&m_sTextColor.m_sColor);
    }
}

// FUNCTION: AOA_2_8_0 0x55cfb0
// ?SetTarget@CDxTgtWin@@QAEXPAVCGameShip@@_N@Z
void CDxTgtWin::SetTarget(CGameShip* pcTarget, bool bCurrent)
{
    m_bViewDirty = false;
    if (m_pcTarget && !pcTarget)
    {
        m_cTexts[ceTextSystem].m_cText.Empty();
        for (unsigned int i = 0; i < m_cTexts.GetCount(); i++)
            m_cTexts[i].Empty();
        m_bShapeDirty = true;
        m_iShape = 0;
        m_bDirty = true;
    }
    if (!m_pcTarget && pcTarget)
        m_bDirty = true;
    if (m_pcTarget != pcTarget)
    {
        m_pcTarget = pcTarget;
        int i;
        int iHeight = m_rcGraph.GetHeight() - 1;
        int iCount = m_aiShields.GetCount();
        for (i = 0; i < iCount; i++)
            m_aiShields[i] = iHeight;
        iCount = m_aiDamage.GetCount();
        for (i = 0; i < iCount; i++)
            m_aiDamage[i] = iHeight;
        m_iGraphPos = m_rcGraph.GetWidth();
        m_cTexts[ceTextName].m_bDirty = true;
    }
    if (m_pcTarget == NULL)
        return;

    int iDisposition = m_pcTarget->m_iWindowMode;
    int iColor = 0;             // the full colour, not the darker one
    UpdateView();
    CShipSystem* pcSystem = g_pcWorld->GetArena()->GetWindow(m_iWindow)->GetSystem();
    if (pcSystem)
    {
        if (!(m_cTexts[ceTextSystem].m_cText == pcSystem->m_cName))
        {
            m_cTexts[ceTextSystem].m_cText = pcSystem->m_cName;
            m_cTexts[ceTextSystem].m_bDirty = true;
        }
    }
    else
    {
        if (!(m_cTexts[ceTextSystem].m_cText == m_pcTarget->GetSystems()->m_cTypeName))
        {
            m_cTexts[ceTextSystem].m_cText = m_pcTarget->GetSystems()->m_cTypeName;
            m_cTexts[ceTextSystem].m_bDirty = true;
        }
    }
    int iShape = m_pcTarget->m_iUnk1b4;
    if (m_iShape != iShape)
    {
        m_iShape = iShape;
        m_bShapeDirty = true;
    }
    if (iDisposition != m_iDisposition)
    {
        m_iDisposition = iDisposition;
        m_cTexts[ceTextName].m_bDirty = true;
        m_bShapeDirty = true;
        m_cTexts[ceTextKey].m_bDirty = true;
        SDispInfo* psNew = &g_cDispMgr.m_cInfos[iDisposition];
        SWinColor* psColor = (SWinColor*)&psNew->m_asColors[iColor].m_sColor;
        m_cShapeList.SetColor(psColor);
        m_cBlock.SetColor(m_cTexts[ceTextKey].m_iBlock, psColor);
        if (bCurrent)
        {
            m_cBlock.SetColor(m_iTitleBlock, &SWinColor(0x52, 0x5b, 0x75));
            m_cBlock.SetColor(m_cTexts[ceTextName].m_iBlock, psColor);
        }
    }
    if (m_bCurrent != bCurrent)
        SetCurrent(bCurrent);
    CGfxObj* pcLabel = m_pcTarget->GetLabel();
    if (!pcLabel)
        return;

    CStr cText((unsigned int)64);
    m_cTexts[ceTextName].SetText(CStr(m_pcTarget->GetName()));
    m_cTexts[ceTextKey].SetText(CStr(g_cDispMgr.m_cInfos[iDisposition].m_acKey));
    if (m_cTexts[ceTextKey].m_bDirty)
        m_cBlock.SetColor(m_cTexts[ceTextKey].m_iBlock, (SWinColor*)&g_cDispMgr.m_cInfos[iDisposition].m_asColors[iColor].m_sColor);
    STgtText* psText = &m_cTexts[ceTextTime];
    float f = pcLabel->m_fTimeToMeet;
    psText->m_dwUnk1c = 12;
    if (f < 9999.0f && f >= 0)
    {
        if (pcLabel->m_fRadius > pcLabel->m_fDist)
        {
            cText = "ins";
            psText->m_dwUnk1c -= 3;
        }
        else
        {
            if (f <= 9.0f)
                cText.Format("%.1f", f);
            else
                cText.Format("%d", (int)f);
            if (cText.m_uLength > 2 && f > 9.0f)
                psText->m_dwUnk1c -= 12;
        }
    }
    else
        cText = "---";
    psText->SetText(cText);

    psText = &m_cTexts[ceTextClosing];
    f = pcLabel->m_fClosing / 10.0f;
    psText->m_dwUnk1c = 9;
    if (f < 9999.0f && f > -9999.0f)
    {
        cText.Format("%d", (int)f);
        if (cText.m_uLength > 3)
            psText->m_dwUnk1c -= 9;
    }
    else
    {
        if (f > 0)
            cText = ">";
        else
            cText = "<";
    }
    psText->SetText(cText);

    psText = &m_cTexts[ceTextSpeed];
    f = pcLabel->m_fSpeed / 10.0f;
    if (f < 9999.0f)
        cText.Format("%d", (int)f);
    else
        cText = "na";
    psText->SetText(cText);

    psText = &m_cTexts[ceTextDistance];
    f = pcLabel->m_fEdgeDist / 10.0f;
    if (f <= 1200.0f)
        cText.Format("%d", (int)f);
    else if (f <= 9999999.0f)
        cText.Format("%.1fk", f / 1000.0f);
    else
        cText = ">10000k";
    psText->SetText(cText);

    psText = &m_cTexts[ceTextDamage];
    cText.Format("%d", (signed char)m_pcTarget->m_fUnk21c);
    psText->SetText(cText);

    psText = &m_cTexts[ceTextBounty];
    int iBounty = (int)m_pcTarget->m_fBounty;
    if (iBounty <= 99999)
        cText.Format("%d", iBounty);
    else
        cText = ">";
    psText->SetText(cText);
}

// FUNCTION: AOA_2_8_0 0x55d980
// ?GetViewRect@CDxTgtWin@@QAEPAUSRect@@XZ
SRect* CDxTgtWin::GetViewRect()
{
    return &m_rcView;
}

// TEMPLATE: AOA_2_8_0 0x55d990
// ??1?$CVarArray@USTgtText@@@@QAE@XZ
// TEMPLATE: AOA_2_8_0 0x55d9d0
// ?Remove@?$CVarArray@USTgtText@@@@QAEXJJ@Z
// TEMPLATE: AOA_2_8_0 0x55db60
// ?Add@?$CVarArray@USTgtText@@@@QAEIIPBUSTgtText@@@Z
// FUNCTION: AOA_2_8_0 0x55ddf0
// ??0STgtText@@QAE@XZ
