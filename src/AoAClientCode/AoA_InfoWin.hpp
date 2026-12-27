// The window that shows a picture from hud.aoa for a few seconds
// (original: D:\dv\aoa\src\AoAClientCode\AoA_InfoWin.cpp, 0x413b90-0x41408f).
// All names are placeholders.
#ifndef AOA_INFOWIN_HPP
#define AOA_INFOWIN_HPP

#include "VarArray.hpp"
#include "WinMgr.hpp"
#include "GfxWinBase.hpp"
#include "DxSurface.hpp"

// VTABLE: AOA_2_8_0 0x593e5c
class CInfoWin : public CGfxWinBase
{
public:
    enum { ceNumImages = 1 };

    CInfoWin();                                                 // 0x413be0
    virtual ~CInfoWin();                                        // slot 0 0x413ce0 (0x413cc0 deleting)
    virtual bool DrawBackground();                              // slot 4 0x413d90
    virtual bool ClearDirty();                                  // slot 5 0x413db0
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x413e10
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x413e80
    virtual void SetSurface(unsigned long dwArg);               // slot 33 0x4010f0

    CVarArray<CDxSurface*>  m_apcImages;                        // +0x12c owned
};

#endif
