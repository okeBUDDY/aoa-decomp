// Intrusive doubly linked list of polymorphic nodes
// (original: ..\..\Src\UtilCode\PtrDList.hpp). Only the parts recovered so far.
#ifndef PTRDLIST_HPP
#define PTRDLIST_HPP

#include "AoAAssert.hpp"

template <class T>
class CPtrDList
{
public:
    CPtrDList()
    {
        m_pcLastNode = NULL;
        m_pcFirstNode = NULL;
        m_uNodeCount = 0;
        m_bUnk = false;
    }
    ~CPtrDList()
    {
        RemoveAll();
    }

    // delete every node (each node unlinks itself in its virtual dtor)
    void RemoveAll()
    {
        while (m_pcLastNode != NULL)
            delete m_pcLastNode;
#line 591
        AOA_ASSERT(m_uNodeCount == 0);
        AOA_ASSERT(m_pcFirstNode == NULL);
        AOA_ASSERT(m_pcLastNode == NULL);
    }

    T*           m_pcFirstNode;     // +0x00
    T*           m_pcLastNode;      // +0x04
    unsigned int m_uNodeCount;      // +0x08
    bool         m_bUnk;            // +0x0c
};

#endif
