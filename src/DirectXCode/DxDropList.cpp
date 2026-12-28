// The Direct3D drop-down list (DirectXCode, 0x523ED0-0x52462F; no assert names
// the file).
#include <memory>  // not used here; the copies of the destructors at the end come from AoA_Scene.obj, which has it
#include "AoAAssert.hpp"
#include "Dx7Api.hpp"
#include "DxWin.hpp"
#include "Str.hpp"
#include "TerrainNames.hpp"
#include "WinTypes.hpp"

#define EDIT_MARGINS 3, 0, 3, 0
#define COLUMN_WIDTH 100
#define COLUMN_INDENT 5
#define DROP_LIST_BACK_COLOR 0u, 0u, 0u, 180u
#define TABLE_TEXT_COLOR 0x9Au, 0x97u, 0xB8u
#define DROP_EDIT_TEXT_COLOR 0xD6u, 0x56u, 0x16u
#define HOVERED_ENTRY_COLOR 255u, 0u, 0u

#if AOA_VERSION >= AOA_2_9_2
// GUESS: not in the exe, the linker dropped it. Known from: the names
// "pcTgtSurface" and "pcFontSurface" stand here in .data, as in asserts.
// Made up: the rest.
void CopyDropFont(CDxSurface* pcTgtSurface, CDxSurface* pcFontSurface) {
  AOA_ASSERT(pcTgtSurface);
  AOA_ASSERT(pcFontSurface);
  pcTgtSurface->Blit(pcFontSurface, NULL, NULL);
}
#endif

// FUNCTION: AOA_2_8_0 0x523ED0
// ??0CDxDropList@@QAE@XZ
CDxDropList::CDxDropList() : m_cBlock(0) {
  SetName("DxDropList");
  m_cBlock.Setup(VERTEX_SCREEN_COLOR_PICTURE);
  m_iFont = DXFONT_MEDIUM_SANS;
  m_dwTexture = 0u;

  m_cEdit.SetName("DropEdit");
  m_cEdit.SetReadOnly(true);
  m_cEdit.SetFont(m_iFont);
  m_cEdit.SetMargins(EDIT_MARGINS);
  m_cEdit.Show(true);
  m_cEdit.SetCanFocus(false);
  m_cEdit.ShowBack(false);

  m_cTable.SetName("DropTable");
  m_cTable.Show(false);
  m_cTable.AddColumn("Drop Item", COLUMN_WIDTH, 0);
  m_cTable.SetColumnHover(0u, true);
  m_cTable.SetColumnIndent(0u, COLUMN_INDENT);
  m_iBlock = m_cBlock.AddRects(1, 0);
  m_cBlock.SetColor(m_iBlock, &SWinColor(DROP_LIST_BACK_COLOR));

  AddChild(&m_cTable, false);
  AddChild(&m_cEdit, false);
  SetParts(&m_cTable, &m_cEdit);
  m_iHoverBlock = m_cBlock.AddFrame(FRAME_PARTS_SIDES, 0);
  m_bHover = false;
  m_iPictureBlock = m_cBlock.AddRects(1, 0);
  m_cBlock.HideAll();
  AddListener(this);
  Show(true);
}

// SYNTHETIC: AOA_2_8_0 0x5240E0
// ??_GCDxDropList@@UAEPAXI@Z

#if AOA_VERSION >= AOA_2_9_2
// FUNCTION: AOA_2_9_2 0x4F47D0
// ?Setup@CDxDropList@@QAEXKPBUSRect@@PBUSWinPoint@@@Z
void CDxDropList::Setup(unsigned long dwTexture, const SRect* psTex,
                        const SWinPoint* psTexSize) {
  if (!g_pcGfx) return;
  m_dwTexture = dwTexture;
  m_cTable.Setup(&g_pcGfx->m_c3DSurface);
#else
// FUNCTION: AOA_2_8_0 0x524100
// ?Setup@CDxDropList@@QAEXPAVCDx7Api@@KPBUSRect@@PBUSWinPoint@@@Z
void CDxDropList::Setup(CDx7Api* pcApi, unsigned long dwTexture,
                        const SRect* psTex, const SWinPoint* psTexSize) {
  m_dwTexture = dwTexture;
  m_cTable.Setup(&pcApi->m_c3DSurface);
#endif
  m_cTable.SetBack(m_dwTexture, psTex, psTexSize,
                   &SWinColor(WINDOW_BACK_COLOR));
  m_bShowBack = m_dwTexture != 0u;
  m_cTable.SetColumnColor(0u, &SWinColor(TABLE_TEXT_COLOR));

#if AOA_VERSION >= AOA_2_9_2
  m_cEdit.Setup(g_pcGfx, m_dwTexture, psTex, psTexSize);
#else
  m_cEdit.Setup(pcApi, m_dwTexture, psTex, psTexSize);
#endif
  m_cEdit.SetColors(&SWinColor(DROP_EDIT_TEXT_COLOR), &SWinColor(0u, 0u, 0u));
  m_cEdit.SetText(m_sRef.m_cName.Str());

  m_cBlock.SetFrameTex(m_iHoverBlock, psTex, psTex, psTex, psTex, psTexSize->x,
                       psTexSize->y);
  m_cBlock.SetColor(m_iHoverBlock, &SWinColor(HOVERED_ENTRY_COLOR));
  m_cBlock.SetTex(m_iBlock, psTex, psTexSize->x, psTexSize->y);
}

// FUNCTION: AOA_2_8_0 0x524260
// ?SetColor@CDxDropList@@UAEXPAUSWinColor@@@Z
void CDxDropList::SetColor(SWinColor* psColor) {
  CWinDropList::SetColor(psColor);
  m_cBlock.SetColor(m_iPictureBlock, psColor);
}

// FUNCTION: AOA_2_8_0 0x524290
// ?SetFont@CDxDropList@@QAEXH@Z
void CDxDropList::SetFont(int iFont) {
  m_iFont = iFont;
  m_cEdit.SetFont(iFont);
}

// FUNCTION: AOA_2_8_0 0x5242B0
// ?OnHover@CDxDropList@@UAEXHHPAUSWinTableCell@@_N@Z
void CDxDropList::OnHover(int iId, int iRow, SWinTableCell* pcCell, bool bOn) {
  if (iId == m_cTable.GetId()) {
    m_bHover = bOn;
    if (bOn) {
      SRect sRect = pcCell->m_sScreen;
      sRect.left -= m_cTable.GetColumn(0, false)->m_iIndent;
      SWinPoint sWidth(1, 1);
      m_cBlock.SetFrame(m_iHoverBlock, &sRect, &sWidth);
    }
  }
}

// FUNCTION: AOA_2_8_0 0x524340
// ?OnSelect@CDxDropList@@UAEXHPAUSWinDropItem@@@Z
void CDxDropList::OnSelect(int iId, SWinDropItem* pcItem) {
  m_bHover = false;
  SWinTableImage* psImage = m_cTable.GetCellImage(pcItem->m_uRow, 0);
  if (psImage)
    m_cBlock.SetTex(m_iPictureBlock, &psImage->m_sSource, psImage->m_sTexSize.x,
                    psImage->m_sTexSize.y);
}

// FUNCTION: AOA_2_8_0 0x524380
// ?OnWinMargins@CDxDropList@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxDropList::OnWinMargins(SWinRef* pcRef, SRect* psMargins) {
  if (pcRef->m_iId == GetId())
    m_cEdit.SetMargins(psMargins->left, psMargins->top, psMargins->right,
                       psMargins->bottom);
}

// FUNCTION: AOA_2_8_0 0x5243C0
// ?OnWinSized@CDxDropList@@UAEXPAUSWinRef@@PAUSRect@@1@Z
void CDxDropList::OnWinSized(SWinRef* pcRef, SRect* psWindow, SRect* psScreen) {
  CWinDropList::OnWinSized(pcRef, psWindow, psScreen);
  if (pcRef->m_iId == GetId()) m_cBlock.SetRect(m_iPictureBlock, psScreen);
}

// FUNCTION: AOA_2_8_0 0x524400
// ?OnWinScreenMoved@CDxDropList@@UAEXPAUSWinRef@@PAUSRect@@@Z
void CDxDropList::OnWinScreenMoved(SWinRef* pcRef, SRect* psScreen) {
  CWinDropList::OnWinScreenMoved(pcRef, psScreen);
  if (pcRef->m_iId == GetId()) m_cBlock.SetRect(m_iPictureBlock, psScreen);
}

// FUNCTION: AOA_2_8_0 0x524440
// ?Draw@CDxDropList@@QAEXPAUIDirect3DDevice7@@@Z
void CDxDropList::Draw(IDirect3DDevice7* piDevice) {
  if (!m_bVisible) return;

  CDxRenderStates& rcRenderStates = g_pcGfx->m_c3DSurface.m_cRenderStates;
  rcRenderStates.Set(D3DRENDERSTATE_ALPHABLENDENABLE, TRUE);
  rcRenderStates.Set(D3DRENDERSTATE_SRCBLEND, D3DBLEND_SRCALPHA);
  rcRenderStates.Set(D3DRENDERSTATE_DESTBLEND, D3DBLEND_INVSRCALPHA);
  CDxStageStates& rcStageStates = g_pcGfx->m_c3DSurface.m_cStageStates;
  rcStageStates.Set(0u, D3DTSS_COLOROP, D3DTOP_MODULATE);
  rcStageStates.Set(0u, D3DTSS_COLORARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0u, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
  rcStageStates.Set(0u, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
  rcStageStates.Set(0u, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
  rcStageStates.Set(0u, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);

  m_cBlock.HideAll();
  if (m_bShowBack && m_cTable.m_bVisible) {
    m_cBlock.Show(m_iBlock);
    SRect sRect = m_sScreen;
    sRect.bottom += m_pcDropTable->m_sWindow.GetHeight();
    m_cBlock.SetRect(m_iBlock, &sRect);
    m_cBlock.Draw(piDevice);
    m_cBlock.Hide(m_iBlock);
  }
  g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
  m_cTable.Draw(piDevice);
  if (m_cTable.m_bVisible && m_bHover) m_cBlock.Show(m_iHoverBlock);
  if (m_bShowPicture) m_cBlock.Show(m_iPictureBlock);
  if (m_bShowEdit) {
    g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
    m_cEdit.Draw(piDevice);
  }
  g_pcGfx->m_pcImageMgr->SetCurrentTexture(m_dwTexture, 0, 0);
  m_cBlock.Draw(piDevice);
}
// FUNCTION: AOA_2_8_0 0x449D80
// ??1CDxDropList@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x449FB0
// ??1CWinDropList@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x44A0D0
// ??1CDxWinTable@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x44A400
// ??1CWinTable@@UAE@XZ
// FUNCTION: AOA_2_8_0 0x44A5D0
// ??1CDxTextBlock@@QAE@XZ
// FUNCTION: AOA_2_8_0 0x44A6E0
// ??1CWinTextBox@@UAE@XZ
