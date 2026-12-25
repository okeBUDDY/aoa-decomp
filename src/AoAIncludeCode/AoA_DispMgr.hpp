// The dispositions a ship can have towards the player: their names, keys and
// colours (AoA_DispMgr.cpp). Placeholder names unless noted.
#ifndef AOA_DISPMGR_HPP
#define AOA_DISPMGR_HPP

#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../GfxCode/GfxColor.hpp"

class CDxSurface;
class CDataStream;

enum EDisposition
{
    DISP_NONE,
    DISP_FRIENDLY,
    DISP_UNFRIENDLY,
    DISP_NEUTRAL,
    DISP_HOSTILE,
    DISP_ALLIED,
    DISP_USER1,
    DISP_USER2,
    DISP_USER3,
    DISP_USER4,
    DISP_USER5,
    DISP_COUNT
};

// One disposition (0x20 bytes).
struct SDispInfo
{
    SDispInfo()                                     // 0x49c830
    {
        m_acKey[0] = '\0';
        m_acKey[1] = '\0';
        m_bShown = true;
    }
    void Write(CDataStream& rcStream);
    void Read(CDataStream& rcStream);
    void Show(bool bShown) { m_bShown = bShown; }
    void SetColor(BYTE ucRed, BYTE ucGreen, BYTE ucBlue)
    {
        m_asColors[0].m_sColor.Set(ucRed, ucGreen, ucBlue, 0xff);
        m_asColors[1].m_sColor.Set(ucRed, ucGreen, ucBlue, 0xff);
        m_asColors[1].m_sColor.Scale(0.6f);
    }

    SGfxPackedColor m_asColors[2];      // +0x00 the colour, and a darker one
    bool            m_bShown;           // +0x10 ships of this disposition are marked on the HUD
    char            m_acKey[2];         // +0x11 the letter that stands for it
    CStr            m_cName;            // +0x14
};

class CDispMgr
{
public:
    CDispMgr();                                     // 0x49b1b0
    // (the destructor 0x49b170 is the compiler's)

    void Write(CDataStream& rcStream);              // 0x49b5e0
    void Read(CDataStream& rcStream);               // 0x49b8f0
    void SetName(int iDisp, char cKey, const char* pcName);     // 0x49bcc0
    // the disposition of a letter, DISP_NONE if there is none
    unsigned int Find(char cKey);                   // 0x49bd00
    // a small mark of kind iKind (a ship's m_iUnk1b4) in the colour of a disposition
    void DrawMark(int iKind, int iDisposition, CDxSurface* pcSurface, int iX, int iY);  // 0x49bd40
    // packs the colours for the format of a surface
    void PackColors(CDxSurface* pcSurface);         // 0x49c1e0

    void Show(int iDisp, bool bShown) { m_cInfos[iDisp].Show(bShown); }

    CVarArray<SDispInfo> m_cInfos;      // +0x00
};
extern CDispMgr g_cDispMgr;             // 0x5e3b48

#endif
