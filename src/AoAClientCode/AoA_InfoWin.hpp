// The window that shows a picture from hud.aoa for a few seconds
// (original: D:\dv\aoa\src\AoAClientCode\AoA_InfoWin.cpp, 0x413b90-0x41408f).
// All names are placeholders.
#ifndef AOA_INFOWIN_HPP
#define AOA_INFOWIN_HPP

#include "../UtilCode/VarArray.hpp"
#include "../GfxCode/WinMgr.hpp"
#include "../GfxCode/GfxWinBase.hpp"
#include "../DirectXCode/DxSurface.hpp"

class CInfoWin : public CGfxWinBase
{
public:
    enum { ceNumImages = 1 };

    CInfoWin();                                                 // 0x413be0
    virtual ~CInfoWin();                                        // slot 0 0x413ce0 (0x413cc0 deleting)
    virtual bool Unknown4();                                    // slot 4 0x413d90
    virtual bool ClearDirty();                                  // slot 5 0x413db0
    virtual bool SetSize(int iWidth, int iHeight, bool bRedraw);        // slot 15 0x413e10
    virtual void SetGfxEngine(void* pcGfxEngine);               // slot 32 0x413e80
    virtual void Unknown33(unsigned long dwArg) {}              // slot 33 0x4010f0

    CVarArray<CDxSurface*>  m_apcImages;                        // +0x12c owned
};

#endif
