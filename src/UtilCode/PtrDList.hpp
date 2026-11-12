// Intrusive doubly linked list of polymorphic nodes
// (original: ..\..\Src\UtilCode\PtrDList.hpp). Only the parts recovered so far.
#ifndef PTRDLIST_HPP
#define PTRDLIST_HPP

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

    T*           m_pcFirstNode;     // +0x00
    T*           m_pcLastNode;      // +0x04
    unsigned int m_uNodeCount;      // +0x08
    bool         m_bUnk;            // +0x0c
};

#endif
