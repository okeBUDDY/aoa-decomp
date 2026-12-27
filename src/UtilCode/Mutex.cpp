// Original file name unknown (UtilCode). Named mutex with a random name.
// FLAGS: /ML /W3 /GX /O2 /Ob2 /DWIN32 /DNDEBUG /D_WINDOWS /D_MBCS /DAOA_NO_ASSERT
#include <windows.h>
#include <stdio.h>
#include "Mutex.hpp"
#include "Random.hpp"

// The utility library's own random number source. Its initializer is the inlined
// constructor and stands just in front of CMutex, the only one that uses it.
// SYNTHETIC: AOA_2_8_0 0x56c2f0
// $E
// GLOBAL: AOA_2_8_0 0x608d60
CRandom g_cRandom;

// FUNCTION: AOA_2_8_0 0x56c520
CMutex::CMutex()
{
    char acName[20];
    sprintf(acName, "%08X%08X", m_hMutex, g_cRandom.RandSigned(2000000000));
    m_hMutex = CreateMutexA(NULL, FALSE, acName);
}

// FUNCTION: AOA_2_8_0 0x56c5f0
void CMutex::Lock()
{
    while (WaitForSingleObject(m_hMutex, INFINITE) != WAIT_OBJECT_0)
        ;
}

// FUNCTION: AOA_2_8_0 0x56c620
void CMutex::Unlock()
{
    ReleaseMutex(m_hMutex);
}
