// CLinkIDList::Find and GetItem, which LinkList.hpp includes for LINKLIST_DEFINE_FIND.
// A file whose functions call them, but that compiles them, includes this at its end.
#ifndef LINKLISTFIND_HPP
#define LINKLISTFIND_HPP

template <class T, class ID>
CLinkIDNode<T, ID>* CLinkIDList<T, ID>::Find(const ID& rcID)
{
    for (CLinkIDNode<T, ID>* pcNode = m_pcFirstNode; pcNode != NULL; pcNode = pcNode->m_pcNext)
    {
        if (pcNode->m_cID == rcID)
            return pcNode;
    }
    return NULL;
}

template <class T, class ID>
T* CLinkIDList<T, ID>::GetItem(const ID& rcID)
{
    CLinkIDNode<T, ID>* pcNode = Find(rcID);
    if (pcNode)
        return pcNode->m_pcItem;
    return NULL;
}

#endif
