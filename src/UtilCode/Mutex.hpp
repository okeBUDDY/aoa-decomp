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

// Holds a mutex while in scope (placeholder name).
class CMutexLock
{
public:
    CMutexLock(CMutex& rcMutex) : m_rcMutex(rcMutex) { m_rcMutex.Lock(); }
    ~CMutexLock() { m_rcMutex.Unlock(); }

    CMutex& m_rcMutex;
};

#endif
