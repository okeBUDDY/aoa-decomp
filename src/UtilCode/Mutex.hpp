// Named mutex wrapper. Class and member names are placeholders.
#ifndef MUTEX_HPP
#define MUTEX_HPP

#include <windows.h>

class CMutex
{
public:
    CMutex();
    ~CMutex() { CloseHandle(m_hMutex); }
    void Lock();
    void Unlock();

    HANDLE m_hMutex;
};

#endif
