// The marks around the targets in the view: dots, brackets, leads and the
// arrows to those out of it (original: D:\dv\aoa\src\DirectXCode\DxTgtIcon.cpp,
// 0x5561e0-0x557da2). Placeholder names, except m_pcTarget and the file's.
#ifndef DXTGTICON_HPP
#define DXTGTICON_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "DxPoster.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../UtilCode/Rect.hpp"
#include "../GfxCode/GfxItemBase.hpp"
#include "../AoAIncludeCode/ShotPredictor.hpp"

class CDx3DSurface;
class CGameShip;

// What the HUD shows of one ship (0x54 bytes).
struct SShipMark
{
    CGameShip*      m_pcShip;           // +0x00
    CGfxItemBase*   m_pcItem;           // +0x04 its label
    BYTE            m_ucUnk08;          // +0x08
    bool            m_bNamed;           // +0x09
    bool            m_bUnk0a;           // +0x0a
    bool            m_bDot;             // +0x0b
    int             m_iDist;            // +0x0c
    bool            m_bUnk10;           // +0x10
    int             m_iPoint;           // +0x14 its position in the list of points
    bool            m_bInView;          // +0x18
    bool            m_bFocus;           // +0x19 the current target
    int             m_iWindow;          // +0x1c the target window it is in, 3 and 4 for others, or -1
    bool            m_bWarned;          // +0x20
    int             m_iTimeLeft;        // +0x24
    SShotPrediction m_sLead;            // +0x28 where to aim
};

typedef CLinkIDList<SShipMark, unsigned int> CShipMarkList;

class CDxTgtIcon : public CDxTex                    // 0x344 bytes
{
public:
    CDxTgtIcon();                                   // 0x5561e0
    virtual ~CDxTgtIcon();                          // 0x5563a0
    void SetTarget(CDx3DSurface* pcTarget);         // 0x5577b0
    void Update(CShipMarkList* pcMarks, CVarArray<CVector>* pcPoints);  // 0x556470
    void Draw(IDirect3DDevice7* piDevice);          // 0x557c60

    // the marks at pvPos on the screen
    void AddAttacker(SShipMark* psMark, SGfxPoint* pvPos);  // 0x556950
    void AddDot(SShipMark* psMark, SGfxPoint* pvPos);       // 0x556ab0
    void AddLead(SShipMark* psMark, SGfxPoint* pvPos);      // 0x556c00
    void AddLead(SShotPrediction* psLead, int iWindow, DWORD dwColor, SGfxPoint* pvPos);   // 0x556ea0
    void AddBrackets(SShipMark* psMark, SGfxPoint* pvPos);  // 0x557080
    void AddArrow(SShipMark* psMark);                       // 0x5573b0

    enum
    {
        ceListLines     = 0,
        ceListTriangles = 1,
        ceListIcons     = 2,
        ceListCount     = 3,
        ceWindowCount   = 3
    };

    CDx3DSurface*       m_pcTarget;                 // +0x58
    CShotPredictor      m_cPredictor;               // +0x5c
    SShotPrediction     m_asLeads[ceWindowCount];   // +0x6c for the systems targeted
    CVarArray<CGfxList> m_cLists;                   // +0xf0
    CVarArray<DWORD>    m_cTexts;                   // +0x104 the numbers of the windows
    DWORD               m_dwUnk118;
    DWORD               m_dwUnk11c;
    SRect               m_arcMarks[5];              // +0x120 the marked ships' rectangles, by window
    CDxPoster           m_acRings[ceWindowCount];   // +0x170 around the systems targeted
};

typedef char CDxTgtIconSizeCheck[sizeof(CDxTgtIcon) == 0x344 && sizeof(SShipMark) == 0x54 ? 1 : -1];

#endif
