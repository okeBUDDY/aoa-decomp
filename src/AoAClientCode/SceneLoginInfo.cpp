// Scene helpers that load the player's login info (original file unknown;
// linked just before AoA_StationDlg.cpp).
#include "StdAfx.h"
#include "../UtilCode/NoThrowDelete.hpp"   // this obj saw a throw() operator delete
#include "AoAScene.h"
#include "../AoAIncludeCode/PlayerLoginInfo.hpp"
#include "../UtilCode/DataFile.hpp"

#define DATAFILE_READ   5

// FUNCTION: 0x455c10
bool CAoAScene::LoadLoginInfo(CPlayerLoginInfo* pcInfo, const char* pcLogin)
{
    CDataFile cFile;
    CStr cPath;
    cPath.Format("%s\\%s_.lgn", pcLogin, pcLogin);
    cFile.Open(cPath.m_pcStr, DATAFILE_READ);
    if (cFile.m_bLoaded && cFile.m_uSize)
    {
        bool bResult = pcInfo->Read(cFile.m_cData);
        return bResult;
    }
    return false;
}
