// Picks targets for a ship's turrets (D:\dv\aoa\src\AoAAICode\TargetingAI.cpp).
// The class name is from CTurretAI's log text. Placeholder member names.
#ifndef TARGETINGAI_HPP
#define TARGETINGAI_HPP

#include "../UtilCode/LifeLinker.hpp"
#include "../UtilCode/RadixSort.hpp"
#include "../UtilCode/UpdateCounter.hpp"
#include "../GfxCode/GfxMatrix.hpp"
#include "../AoAIncludeCode/SceneEntityList.hpp"

class CGameShip;
class CGameShipLabel;
class CGfxItemBase;
class CTargetingAI;

// Something that shoots at the targets it is given (0x4e9e80-0x4e9f61, its
// original file name is unknown).
class CTargetSeeker                             // 0x59e808
{
public:
    CTargetSeeker();                            // 0x4e9e80
    virtual ~CTargetSeeker();                   // slot 0, 0x4e9ed0
    virtual bool ChangeTarget(CGameShip* pcTarget);     // slot 1, 0x4e9f20 false: it has that one
    virtual CGfxItemBase* GetGfx() = 0;         // slot 2, what it shoots from

    void SetTargeting(CTargetingAI* pcTargeting);       // 0x4e9ef0
    CGameShip* GetTarget() const { return m_pcTarget; }

    bool          m_bFree;                      // +0x04 waits for a target
    CGameShip*    m_pcTarget;                   // +0x08
    DWORD         m_dwTargetTime;               // +0x0c when it got one
    DWORD         m_dwChangeTime;               // +0x10
    CTargetingAI* m_pcTargeting;                // +0x14
};

// A ship that the targeting knows of.
struct STargetShip
{
    STargetShip() : m_pcShip(NULL), m_dwTime(0), m_bHidden(false), m_uSeekers(0) {}

    CGameShip*   m_pcShip;                      // +0x00
    int          m_iDistSq;                     // +0x04
    DWORD        m_dwTime;                      // +0x08 when to try again, if hidden
    bool         m_bHidden;                     // +0x0c something is in the way
    unsigned int m_uSeekers;                    // +0x10 how many shoot at it
};

class CTargetingAI : public CLifeLinker         // 0x174 bytes, 0x59e798
{
public:
    CTargetingAI();                             // 0x4e7210
    virtual ~CTargetingAI();                    // slot 3, 0x4e76a0

    void DropSeekers()                          // the seekers forget us (placeholder name)
    {
        for (unsigned int i = 0; i < m_cSeekers.GetCount(); i++)
            m_cSeekers[i]->m_pcTargeting = NULL;
    }
    void SetGfxObj(CGameShipLabel* pcGfx);      // 0x4e7860 links the ship's graphics object
    void SetOffset(const CVector* pvOffset);    // 0x4e7a00 how far a seeker is from the ship's middle
    void SetRange(DWORD dwRange);               // 0x4e7a60
    void AddTeam(DWORD dwTeam);                 // 0x4e7a70
    void RemoveTeam(DWORD dwTeam);              // 0x4e7ba0
    void AddSeeker(CTargetSeeker* pcSeeker);    // 0x4e7c90
    void RemoveSeeker(CTargetSeeker* pcSeeker); // 0x4e7db0
    void Update(DWORD dwNow);                   // 0x4e7ea0
    void UpdateTarget(CGameShip* pcShip);       // 0x4e82f0
    void UpdateObstacle(CGameShip* pcShip);     // 0x4e8790
    void AssignTargets();                       // 0x4e89e0 the nearest first
    CTargetSeeker* FindSeeker(CGfxItemBase* pcTarget);  // 0x4e8a70 the nearest free one that can hit it
    // whether pcShip can be hit from pcFrom; with bLeave a seeker gives it up if not
    bool CanHit(CGfxItemBase* pcFrom, CGameShip* pcShip, bool bLeave);  // 0x4e8d90
    void ChangeTarget(CGameShip* pcNew, CGameShip* pcOld);      // 0x4e8f90 counts the seekers
    // whether something is in a shot's way
    bool IsBlocked(CGfxItemBase* pcTarget, const CVector& rvStart, const CVector& rvDir, float fDist,
                   CGfxItemBase* pcSelf);       // 0x4e9020

    CGfxItemBase* GetGfx() { return (CGfxItemBase*)GetLinkByData(0x51870005); }
    void RemoveTargetAt(unsigned int uIndex)
    {
        m_cTargets.Remove(uIndex, uIndex);
        m_cByDist.Remove(uIndex, uIndex);
    }
    STargetShip* FindTarget(CGameShip* pcShip)
    {
        for (unsigned int i = 0; i < m_cTargets.GetCount(); i++)
            if (m_cTargets[i].m_pcShip == pcShip)
                return &m_cTargets[i];
        return NULL;
    }

    void SetNow(DWORD dwNow) { m_dwNow = dwNow; }
    void AddRule(DWORD dwRule)
    {
        for (unsigned int i = 0; i < m_cRules.GetCount(); i++)
            if (m_cRules[i] == dwRule)
                return;
        m_cRules.Add(dwRule);
    }
    void SetPos(const CVector& rvPos) { m_vPos = rvPos; }

    CSceneEntityList           m_cObstacleList; // +0x020
    CSceneEntityList           m_cTargetList;   // +0x060
    CVarArray<STargetShip>     m_cObstacles;    // +0x0a0 big things near the ship
    CVarArray<STargetShip>     m_cTargets;      // +0x0b4
    CVarArray<CTargetSeeker*>  m_cSeekers;      // +0x0c8
    CRadixSort                 m_cByDist;       // +0x0dc m_cTargets' distances
    CVarArray<DWORD>           m_cRules;        // +0x110
    CVarArray<DWORD>           m_cTeams;        // +0x124 friends
    bool                       m_bUnk138;       // +0x138
    bool                       m_bUnk139;       // +0x139 ships in state 1
    bool                       m_bUnk13a;       // +0x13a labelled ships
    bool                       m_bUnk13b;       // +0x13b ships with a script
    DWORD                      m_dwMinRadius;   // +0x13c
    DWORD                      m_dwRange;       // +0x140
    DWORD                      m_dwNow;         // +0x144 of the last Update
    DWORD                      m_dwMaxGap;      // +0x148 m_dwRange and what the ship flies in three seconds
    DWORD                      m_dwUnk14c;      // +0x14c
    unsigned int               m_uMaxSeekers;   // +0x150 on one target
    DWORD                      m_dwUnk154;      // +0x154
    CUpdateUser                m_cUpdate;       // +0x158
    CVector                    m_vPos;          // +0x164 the ship's
    int                        m_iRadius;       // +0x170

    static CUpdateCounter<CUpdateUser> s_cCounter;      // 0x5e42a0
};

typedef char CheckTargetingAI[sizeof(CTargetingAI) == 0x174 ? 1 : -1];

#endif
