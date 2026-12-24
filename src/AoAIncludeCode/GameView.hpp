// Views on the game: objects linked to it that it tells about its ships
// (the CClassLinker of ..\..\Src\UtilCode\ClassLinker.hpp is the other end).
// Class names are placeholders. Include AoAGame.h first.
#ifndef GAMEVIEW_HPP
#define GAMEVIEW_HPP

class CAoAGame;
class CGameShip;

// A view linked to a CClassLinker (ClassLinker.hpp): the other half of
// CClassView, which only names what the linker itself touches.
template <class LINKER>
class CLinkedView
{
public:
    CLinkedView()
    {
        m_pcSelf = this;
        m_pcLinker = NULL;
        m_dwViewId = ((DWORD)this & 0xffffff) | 0x14000000;
    }
    virtual ~CLinkedView()                                      // slot 0 0x455e00
    {
        if (m_pcLinker)
        {
            NotifyUnlinked();
            m_pcLinker->RemoveView((CClassView*)this);
        }
    }
    void NotifyUnlinked() { OnUnlinked(m_pcLinker->m_pcSelf); }
    virtual void OnLinked(CClassLinker<LINKER>* pcSelf) {}      // slot 1 0x44e7f0
    virtual void SetLinker(LINKER* pcLinkBase, DWORD dwFlags)   // slot 2 0x455d10
    {
#line 346
        AOA_ASSERT(pcLinkBase);
        if (m_pcLinker)
            m_pcLinker->RemoveView((CClassView*)this);
        if (dwFlags == 0xffff)
        {
            m_pcLinker = pcLinkBase;
            OnLinked(m_pcLinker->m_pcSelf);
        }
        else
        {
            pcLinkBase->AddView((CClassView*)this);
            m_pcLinker = pcLinkBase;
            OnLinked(m_pcLinker->m_pcSelf);
        }
    }
    virtual void OnUnlinked(CClassLinker<LINKER>* pcSelf) {}    // slot 3 0x44e7f0
    virtual void Unlink(DWORD dwFlags)                          // slot 4 0x40e380
    {
        if (m_pcLinker)
        {
            OnUnlinked(m_pcLinker->m_pcSelf);
            if (dwFlags == 0xffff)
                m_pcLinker = NULL;
            else
                m_pcLinker->RemoveView((CClassView*)this);
        }
    }
    virtual void OnUpdate(int iWhat) {}                         // slot 5 0x44e7f0

    LINKER*      m_pcLinker;            // +0x04
    CLinkedView* m_pcSelf;              // +0x08
    DWORD        m_dwViewId;            // +0x0c
};

// A view on the game: the slots IGenView names, with nothing to do by default.
class CGameView : public CLinkedView<CAoAGame>
{
public:
    virtual void OnEvent1(CGameShip* pcShip) {}                 // slot 6
    virtual void OnEvent2(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent3(CGameShip* pcShip) {}
    virtual void OnEvent5(CGameShip* pcShip) {}
    virtual void OnEvent6(CGameShip* pcShip, bool bSelf) {}     // slot 10
    virtual void OnEvent4(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent7(CGameShip* pcShip) {}
    virtual void OnEvent8(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent9(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent10(CGameShip* pcShip, bool bSelf) {}    // slot 15
    virtual void OnEvent12(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent11(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent13(CGameShip* pcShip, bool bSelf) {}
    virtual void OnEvent14() {}                                 // slot 19
};

#endif
