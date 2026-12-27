// AoAClientCode\ServerEntry.h (guessed name): one entry of the list of login and station servers. The
// place of its deleting destructor in AoA_Client_Comm.cpp shows that it stood in front of ClientComm.h.
#ifndef SERVERENTRY_H
#define SERVERENTRY_H

#include "SockAddr.hpp"

// One login/station server. The list is a chain owned by its head.
struct SServerEntry
{
    SServerEntry() { m_pNext = NULL; m_iId = 0; m_dwUnk56c = 0; }
    ~SServerEntry()
    {
        if (m_pNext != NULL)
        {
            delete m_pNext;
            m_pNext = NULL;
        }
    }

    int           m_iId;            // +0x000
    CSockAddr     m_cAddr;          // +0x004
    DWORD         m_dwUnk56c;       // +0x56c
    SServerEntry* m_pNext;          // +0x570
};

#endif
