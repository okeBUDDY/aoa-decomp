// The window that shows a picture from hud.aoa for a few seconds
// (original: D:\dv\aoa\src\AoAClientCode\AoA_InfoWin.cpp, 0x413B90-0x41408F).
// All names are placeholders.
#ifndef AOA_INFOWIN_HPP
#define AOA_INFOWIN_HPP

#include "DxSurface.hpp"
#include "GfxWinBase.hpp"
#include "VarArray.hpp"
#include "WinMgr.hpp"

// VTABLE: AOA_2_8_0 0x593E5C
class CInfoWin : public CGfxWinBase {
 public:
  enum { ceNumImages = 1 };

  CInfoWin();                     // 0x413BE0
  virtual ~CInfoWin();            // slot 0 0x413CE0 (0x413CC0 deleting)
  virtual bool DrawBackground();  // slot 4 0x413D90
  virtual bool ClearDirty();      // slot 5 0x413DB0
  virtual bool SetSize(int iWidth, int iHeight,
                       bool bRedraw);                // slot 15 0x413E10
  virtual void SetGfxEngine(void* pcGfxEngine);      // slot 32 0x413E80
  virtual void SetSurface(unsigned long dwSurface);  // slot 33 0x4010F0

  CVarArray<CDxSurface*> m_apcImages;  // +0x12C owned
};

#endif
