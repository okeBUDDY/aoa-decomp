// The target windows and the brackets that mark their targets (original:
// D:\dv\aoa\src\AoAClientCode\AoA_TgtWinMgr.cpp, 0x41dff0-0x41ea4f, vtable
// 0x594488, 0x5c bytes). Placeholder names, except the logged ones.
// AoASceneParts.h has a short form of this class for the scene.
#ifndef AOA_TGTWINMGR_HPP
#define AOA_TGTWINMGR_HPP

#include "AoA_TgtWin.hpp"
#include "VarArray.hpp"

class CAoAGame;
class CAoAGfx;
class CArenaInfo;
class CGameSelf;
class CGameShip;
class CGfxTgtBracket;

// VTABLE: AOA_2_8_0 0x594488
class CTgtWinMgr : public CGfxWinMgr
{
public:
    enum { ceNumBrackets = 3 };

    CTgtWinMgr();                                               // 0x41dff0
    virtual ~CTgtWinMgr();                                      // slot 0 0x41e180 (0x41e130 deleting)
    virtual void Draw(unsigned long dwDest);                    // slot 1 0x41e520
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 3 0x41e480

    void Init(unsigned int uCount, CAoAGame* pcWorld, CArenaInfo* pcTgtInfo);   // 0x41e260
    unsigned int GetFocusedWin();                               // 0x41e5b0 focuses the first if none is
    void Refresh(CGameShip* pcShip);                            // 0x41e5f0 the windows that show pcShip
    void Drop(CGameShip* pcShip);                               // 0x41e630 pcShip is gone
    void ToggleWindows();                                       // 0x41e670
    void Update();                                              // 0x41e6b0

    CAoATgtWin* GetIndexedWin(long lIndex)
    {
        if (lIndex >= (long)m_cTgtWinArray.GetCount())
        {
            g_cLog.Printf("(Error Check) CAoATgtWinMgr::GetIndexedWin: lIndex(%d) is out of range", lIndex);
            return NULL;
        }
        return m_cTgtWinArray[lIndex];
    }
    CAoATgtWin* GetCurWin() { return m_cTgtWinArray[GetFocusedWin()]; }

    void DeleteWins()
    {
        for (unsigned int i = 0; i < m_cTgtWinArray.GetCount(); i++)
        {
            if (m_cTgtWinArray[i])
            {
                delete m_cTgtWinArray[i];
                m_cTgtWinArray[i] = NULL;
            }
        }
    }

    void SetArena(CArenaInfo* pcArena) { m_pcTgtInfoRef = pcArena; }

    CAoAGfx*        m_pcGfx;                                    // +0x24
    CGameSelf*      m_pcSelfRef;                                // +0x28
    CAoAGame*       m_pcWorld;                                  // +0x2c
    CArenaInfo*     m_pcTgtInfoRef;                             // +0x30
    CVarArray<CAoATgtWin*>     m_cTgtWinArray;                  // +0x34
    CVarArray<CGfxTgtBracket*> m_cTgtBktArray;                  // +0x48 one for each window
};

#endif
