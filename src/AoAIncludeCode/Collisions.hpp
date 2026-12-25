// The collisions between the game's ships (Collisions.cpp).
#ifndef COLLISIONS_HPP
#define COLLISIONS_HPP

#include "../UtilCode/PtrDList.hpp"
#include "../GfxCode/GfxMatrix.hpp"
#include "../AoAClientCode/AoAGame.h"

// An object that takes part in collisions. Placeholder name.
struct SCollisionObj
{
    SCollisionObj(CGameShip* pcObj)
    {
        m_pcObj = pcObj;
        m_vLastPos.Set(0.0f, 0.0f, 0.0f);
        m_dwLastTime = 0;
    }

    CGameShip* m_pcObj;                 // +0x00
    CVector    m_vLastPos;              // +0x04 where a missile was at m_dwLastTime
    DWORD      m_dwLastTime;            // +0x10
};

// The collisions between the game's ships (Collisions.cpp; the class name is
// from its log texts). Ticked first in CAoAGame::Update.
class CCollisions
{
public:
    CCollisions();                                              // 0x4b5b60
    ~CCollisions();                                             // 0x4b5b80
    void Reset() { m_cObjects.RemoveAll(); m_cMissiles.RemoveAll(); }
    void Update();                                              // 0x4b6080
    void UpdateMissiles();                                      // 0x4b6610 (placeholder name)
    // the shake, spin and sound of a collision, fHit is 0 to 1
    void Notify(CGameShip* pcObj, CGameShip* pcOther, float fHit);  // 0x4b6f50
    // another client says that pcShip ran into pcSelf
    void Track(CGameShip* pcShip, CGameShip* pcSelf, const CVector* pvVelocity);    // 0x4b6de0
    void DoCollisionReflections(CGameShip* pcObjS, CGameShip* pcObjT, struct SGfxTouch* psTouch);   // 0x4b7280
    // off a station's shield (placeholder name)
    void DoShieldReflection(CGameShip* pcObjS, CGameShip* pcObjT, const CVector* pvNormal);  // 0x4b79a0
    void OnObjectCreated(CGameObj* pcObject);                   // 0x4b5dc0
    void OnObjectGone(CGameShip* pcShip);                       // 0x4b6030 (placeholder name)
    void CollideWithPowerup(CGameShip* pcObj, CGameShip* pcPowerup);    // 0x4b7f30
    void CollideWithWarp(CGameShip* pcObj, CGameShip* pcWarp);          // 0x4b8230
    void CollideWithFlag(CGameShip* pcObj, CGameShip* pcFlag);          // 0x4b8310
    void CollideWithCaptureFlag(CGameShip* pcObj, CGameShip* pcFlag);   // 0x4b8b90

    static CPtrDNode<SCollisionObj>* Find(CPtrDataList<SCollisionObj>& rcList, CGameShip* pcObj)
    {
        for (CPtrDNode<SCollisionObj>* pcNode = rcList.GetFirstNode(); pcNode; pcNode = pcNode->GetNext())
            if (pcNode->GetItem()->m_pcObj == pcObj)
                return pcNode;
        return NULL;
    }

    CPtrDataList<SCollisionObj> m_cObjects;     // +0x00
    CPtrDataList<SCollisionObj> m_cMissiles;    // +0x10
    long                        m_lFlagTime;    // +0x20 server param FLAGDISABLEDFOR
};

#endif
