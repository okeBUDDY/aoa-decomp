// The marks around the targets in the view: dots, brackets, leads and the
// arrows to those out of it (original: D:\dv\aoa\src\DirectXCode\DxTgtIcon.cpp,
// 0x5561e0-0x557da2). Placeholder names, except m_pcTarget and the file's.
#ifndef DXTGTICON_HPP
#define DXTGTICON_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "DxPoster.hpp"
#include "LinkList.hpp"
#include "Rect.hpp"
#include "GfxItemBase.hpp"
#include "ShotPredictor.hpp"

class CDx3DSurface;
class CGameShip;

// What the HUD shows of one ship (0x54 bytes).
class CGfxLinkItem;                 // AoA_Gfx.hpp

typedef CLinkIDList<CGfxLinkItem, unsigned int> CShipMarkList;

// VTABLE: AOA_2_8_0 0x59f640
class CDxTgtIcon : public CDxTexView                    // 0x344 bytes
{
public:
    CDxTgtIcon();                                   // 0x5561e0
    virtual ~CDxTgtIcon();                          // 0x5563a0
    void SetTarget(CDx3DSurface* pcTarget);         // 0x5577b0
    void Update(CShipMarkList* pcMarks, CVarArray<CVector>* pcPoints);  // 0x556470
    void Draw(IDirect3DDevice7* piDevice);          // 0x557c60

    // the marks at pvPos on the screen
    void AddAttacker(CGfxLinkItem* psMark, SGfxPoint* pvPos);  // 0x556950
    void AddDot(CGfxLinkItem* psMark, SGfxPoint* pvPos);       // 0x556ab0
    void AddLead(CGfxLinkItem* psMark, SGfxPoint* pvPos);      // 0x556c00
    void AddLead(SShotPrediction* psLead, int iWindow, DWORD dwColor, SGfxPoint* pvPos);   // 0x556ea0
    void AddBrackets(CGfxLinkItem* psMark, SGfxPoint* pvPos);  // 0x557080
    void AddArrow(CGfxLinkItem* psMark);                       // 0x5573b0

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

typedef char CDxTgtIconSizeCheck[sizeof(CDxTgtIcon) == 0x344 ? 1 : -1];

#endif
