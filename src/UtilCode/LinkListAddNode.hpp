// CLinkIDList::AddNode(const ID&), which LinkList.hpp includes for LINKLIST_DEFINE_ADDID.
// A file whose functions call it, but that compiles it, includes this at its end.
#ifndef LINKLISTADDNODE_HPP
#define LINKLISTADDNODE_HPP

template <class T, class ID>
CLinkIDNode<T, ID>* CLinkIDList<T, ID>::AddNode(const ID& rcID)
{
    if (HasUniqueIDs())
    {
        CLinkIDNode<T, ID>* pcOld = Find(rcID);
        if (pcOld)
            pcOld->DeleteNode();
    }
    CLinkIDNode<T, ID>* pcNode = new CLinkIDNode<T, ID>(this, rcID);
#line 414 "LinkList.hpp"
    AOA_ASSERT(pcNode == m_pcLastNode);
    return m_pcLastNode;
}

#endif
