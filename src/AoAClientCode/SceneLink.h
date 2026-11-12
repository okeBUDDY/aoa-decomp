// A registration with an owner (vtable 0x59552c, dtor 0x44ae40); it detaches
// itself from the owner when destroyed. Placeholder names.
#ifndef SCENELINK_H
#define SCENELINK_H

class CSceneLink;
class CSceneLinkOwner
{
public:
    virtual void Unknown0();
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void Remove(CSceneLink* pcLink);    // slot 3

    BYTE  m_abUnrecovered[0x34];
    DWORD m_dwUnk38;                 // +0x38
};

class CSceneLink
{
public:
    CSceneLink()
    {
        m_pSelf = this;
        m_pcOwner = NULL;
        m_dwId = ((DWORD)this & 0xffffff) | 0x14000000;
    }
    virtual ~CSceneLink()
    {
        Detach();
    }
    virtual void Unknown1();
    virtual void Unknown2();
    virtual void OnDetach(DWORD dwArg);         // slot 3

    void Detach()
    {
        if (m_pcOwner != NULL)
        {
            OnDetach(m_pcOwner->m_dwUnk38);
            m_pcOwner->Remove(this);
        }
    }

    CSceneLinkOwner* m_pcOwner;      // +0x04
    CSceneLink*      m_pSelf;        // +0x08
    DWORD            m_dwId;         // +0x0c (address bits | 0x14000000)
};

#endif
