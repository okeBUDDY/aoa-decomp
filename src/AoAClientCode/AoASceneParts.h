// The objects CAoAScene's constructor (0x44a730) creates. Names are
// placeholders taken from the source file each constructor sits in; only the
// sizes, constructors and the few members the scene touches are recovered.
#ifndef AOASCENEPARTS_H
#define AOASCENEPARTS_H

class CGfxChatWin;                     // AoAGfxChatWin.hpp

struct IDirect3DDevice7;

// Member at scene +0x48: three cleared words and a destructor.
class CSceneList
{
public:
    CSceneList()
    {
        m_pcFirst = NULL;
        m_pcLast = NULL;
        m_uCount = 0;
    }
    ~CSceneList();

    void*        m_pcFirst;
    void*        m_pcLast;
    unsigned int m_uCount;
};

#include "AoA_Input_Proc.hpp"
#include "SceneLink.h"

// Member at scene +0x1a4 (ctor 0x448b90).
class CSceneNode;
class CSceneNodeList : public CPtrDList<CSceneNode>
{
public:
    CSceneNodeList();
    ~CSceneNodeList();
};

// 8-byte slot, 400 of them at scene +0xe4 (only the first 100 words are
// cleared each frame). UpdateActiveEntityList fills one per visible ship.
class CGameShip;
struct SSceneSlot
{
    WORD       m_wX;                 // +0x00 its place in the radar window
    WORD       m_wY;                 // +0x02
    CGameShip* m_pShip;              // +0x04
};

#include "../GfxCode/ChaseView.hpp"

class CDxSurface;

// The scene's windows and their managers have headers of their own.
class CDamageDisp;                   // AoA_DamageDisp.hpp
class CDxMslDisplay;                 // DxMslDisplay.hpp
class CDxTexShow;                    // DxTexShow.hpp
class CDxTgtShipWin;                 // DxTgtShipWin.hpp
class CDxTgtWinSet;                  // DxTgtWin.hpp
class CExplosionHdlr;                // ExplosionHdlr.hpp
class CGameInfoDisp;                 // AoA_GameInfoDisp.hpp
class CGfxWinMgr;                    // GfxWinBase.hpp
class CJoyCfgWin;                    // JoyCfgWinDx.hpp
class CMentorDisplay;                // MentorDisplay.hpp
class COptionsDisplay;               // OptionsDisplay.hpp
class CPointProjection;              // PointProjection.hpp
class CPointProjWin;                 // TimeWinDx.hpp
class CRadarDisplay;                 // AoA_RadarDisp.hpp
class CRangeDisplay;                 // AoA_RadarDisp.hpp
class CTgtWinMgr;                    // AoA_TgtWinMgr.hpp
class CUserListDx;                   // UserListDx.hpp
class CWinMgr;                       // WinMgr.hpp

#include "../AoAIncludeCode/KeyMgr.hpp"
#include "../AoAIncludeCode/MusicEngine.hpp"
class CGameShip;
class CGameSelf;
typedef char CDxTexSizeCheck[sizeof(CDxTex) == 0x58 ? 1 : -1];
extern CDxTexShow*    g_pcTexShow;        // 0x5e352c
extern CDxTgtShipWin* g_pcTgtShipWin;    // 0x5e3530
extern CGameWndMgr*   g_pcGameWndMgr;    // 0x6077a8

#endif
