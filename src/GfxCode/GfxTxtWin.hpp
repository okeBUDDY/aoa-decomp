// Scrolling text window (original: D:\dv\aoa\src\GfxCode\GfxTxtWin.cpp,
// 0x4ec5f0-0x4ee1c0, vtable 0x59ea04, 37 slots, 0x174 bytes). It keeps a list
// of text rows ("m_cTextRowLL"), each keyed by a running row number, and can
// take typed text when editable.
#ifndef GFXTXTWIN_HPP
#define GFXTXTWIN_HPP

#include "GfxWinBase.hpp"

// One line of text (0x24 bytes).
// VTABLE: AOA_2_8_0 0x59e9f8
class CGfxTextRow
{
public:
    CGfxTextRow();
    virtual ~CGfxTextRow();                          // slot 0 0x4ec5f0 deleting, 0x4ec610
    virtual void Free();                             // slot 1 0x4ec690
    virtual void Clear();                            // slot 2 0x4ec6c0

    CStr& GetText() { return m_cText; }
    void SetWidth(int iWidth) { m_iWidth = iWidth; }
    void AddWidth(int iWidth) { m_iWidth += iWidth; }
    void SetColor(unsigned long dwColor)
    {
        m_dwColor = dwColor;
        SetBit(m_dwFlags, 1);
    }
    static void SetBit(unsigned long& rdwFlags, unsigned long dwBit) { rdwFlags |= dwBit; }

    unsigned long m_dwFlags;         // +0x04 bit 0 m_dwColor is set
    int           m_iWidth;          // +0x08 in pixels
    CStr          m_cText;           // +0x0c
    unsigned long m_dwColor;         // +0x18 RGB from a "[rgb r g b]" tag
    unsigned long m_adwUnk1c[2];     // +0x1c
};

// Told when a row is finished (Return in an editable window).
// VTABLE: AOA_2_8_0 0x594714
class IGfxTxtNotify
{
public:
    virtual void OnLine(unsigned long dwTag, CStr* pcText) {}
};

// VTABLE: AOA_2_8_0 0x59ea04
class CGfxTxtWin : public CGfxWinBase
{
public:
    typedef CPtrDNode<CGfxTextRow> CRowNode;

    CGfxTxtWin();                                    // 0x4ec6e0
    CGfxTxtWin(const CStr& rcText);                  // 0x4ec860
    virtual ~CGfxTxtWin();                           // 0x4ec9e0

    virtual void Init();                             // slot 1 0x4ecb40
    virtual bool SetKeyMgr(CKeyMgr* pcKeyMgr);       // slot 3 0x4ecd80
    virtual bool DrawBackground();                   // slot 4 0x4ed540
    virtual bool ClearDirty();                       // slot 5 0x4ed550
    virtual void ScrollUp();                         // slot 28 0x4edcd0 scroll up a row
    virtual void ScrollDown();                       // slot 29 0x4edd10 scroll down a row
    virtual void ScrollToTop();                      // slot 30 0x4edd50 scroll to the top
    virtual void ScrollToEnd();                      // slot 31 0x4edd90 back to the saved row
    virtual void SetSurface(unsigned long dwSurface);    // slot 33 0x4ecae0 remeasures every row
    virtual void Printf(const char* pcFormat, ...);  // slot 34 0x4ed2b0
    virtual bool AddChar(char c);                    // slot 35 0x4ece90
    virtual void NewLine();                          // slot 36 0x4ecfe0

    void Clear();                                    // 0x4ecbd0
    CStr* GetLastRowText();                          // 0x4edaa0
    CRowNode* AddRow(const unsigned long& dwID, CGfxTextRow* p) { return m_cTextRowLL.Add(p, dwID, true); }
    void ClearLastRow();                             // 0x4edae0
    CGfxTextRow* SetRow(unsigned int uRow, const char* pcText);   // 0x4edb30
    void SetTextColor(const SGfxColor& rsColor);     // 0x4eddb0
    void SetTopRow(CRowNode* pcNode) { m_pcTopRow = pcNode; }
    void SetCursor(unsigned int uCursor) { m_uCursor = uCursor; }
    void SetDirty() { m_bDirty = true; }
    static void ReserveRow(CRowNode* pcNode) { pcNode->m_pcItem->GetText().Reserve(0x400); }
    void SetSavedTop(CRowNode* pcNode) { m_pcSavedTop = pcNode; }
    void SetEditable(bool b) { m_bEditable = b; }
    void SetFollowLast(bool b) { m_bFollowLast = b; }
    void SetRowGap(int iValue) { m_iRowGap = iValue; }
    void SetAutoScroll(bool b) { m_bAutoScroll = b; }
    void SetShowCursor(bool b) { m_bShowCursor = b; }
    void SetShowTail(bool b) { m_bShowTail = b; }
    void SetCursorStyle(unsigned long dwValue)
    {
        m_dwCursorStyle = dwValue;
        m_bDirty = true;
    }
    void SetNotify(IGfxTxtNotify* pcNotify);         // 0x4ede40

    unsigned char m_bShowCursor : 1; // +0x12c bit 0
    unsigned char m_bAutoScroll : 1; //        bit 1
    unsigned char m_bShowTail : 1;   //        bit 2
    unsigned long m_uUnk130 : 29;    // +0x130 only ever copied
    bool          m_bFollowLast;     // +0x134 keep the last row in view
    unsigned long m_dwCursorStyle;   // +0x138
    unsigned long m_dwUnk13c;        // +0x13c
    unsigned int  m_uMaxRows;        // +0x140 100 by default
    int           m_iCharExtra;      // +0x144 SetTextCharacterExtra
    unsigned long m_dwTextColor;     // +0x148
    int           m_iRowGap;         // +0x14c
    unsigned int  m_uCursor;         // +0x150 column in the last row
    unsigned long m_dwRowCount;      // +0x154 ID of the last row
    CPtrDataList<CGfxTextRow> m_cTextRowLL;   // +0x158
    CRowNode*     m_pcTopRow;        // +0x168 first row drawn
    CRowNode*     m_pcSavedTop;      // +0x16c
    IGfxTxtNotify* m_pcNotify;       // +0x170
};

#endif
