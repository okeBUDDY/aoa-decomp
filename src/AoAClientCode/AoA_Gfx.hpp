// The game's Direct3D layer (original: ..\..\Src\AoAClientCode\AoA_Gfx.hpp;
// AoA_Gfx.cpp, ctor 0x43a2a0, dtor 0x43aa10, sizeof 0x4694). The scene owns it
// as m_pcGfx and publishes it as g_pDx7Api. Member and helper class names are
// placeholders named after their offsets or constructor addresses.
#ifndef AOA_GFX_HPP
#define AOA_GFX_HPP

#include "../DirectXCode/Dx7Api.hpp"
#include "../DirectXCode/DxFVF.hpp"
#include "../DirectXCode/DxWaveCube.hpp"
#include "../DirectXCode/DxBox.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"
#include "../GfxCode/GdiFont.hpp"
#include "../GfxCode/WinMgr.hpp"
#include "AoA_Grid.hpp"
#include "../UtilCode/AoAAssert.hpp"
#include "PointProjector.hpp"
#include "../DirectXCode/DxWin.hpp"
#include "../AoAIncludeCode/ShotPredictor.hpp"
#include "StarMap.hpp"

// Element types of the arrays below. Only their identity matters so far: each
// one gets its own CVarArray<T>::Remove (0x41ea50, 0x441c10, 0x441ce0, ...).
// A ship's name tag (m_a2cb8; CVarArray Remove 0x465d00).
struct SGfxElem465d00
{
    SGfxElem465d00()
    {
        m_pcItem = NULL;
        m_dwShipId = 0;
        m_dwTextId = 0;
        m_dwTextId2 = 0;
        m_dwTextId3 = 0;
    }
    void SetItem(class CGfxLinkItem* pcItem) { m_pcItem = pcItem; }
    void SetShipId(DWORD dwId) { m_dwShipId = dwId; }
    void SetText(DWORD dwTextId) { m_dwTextId = dwTextId; }
    void ClearOtherTexts() { m_dwTextId3 = 0; m_dwTextId2 = 0; }

    class CGfxLinkItem* m_pcItem;   // +0x00
    DWORD m_dwShipId;    // +0x04 the ship's net id
    DWORD m_dwTextId;    // +0x08 text item of the name
    DWORD m_dwTextId2;   // +0x0c two more
    DWORD m_dwTextId3;   // +0x10
};
class  CGfxElem26d4   { public: virtual ~CGfxElem26d4(); };
// A zone of the arena as it is drawn: a cube with waves, or an edged frame.
class CGfxZone                                           // 0x4a8 bytes
{
public:
    // implicit ctor (0x4433c0) and dtor (0x443420)
    CGfxBox     m_cBox;                  // +0x00
    CDxWaveCube m_cCube;                 // +0x2c
    CDxBox m_cFrame;                // +0x38c
    bool        m_bFrame;                // +0x4a4 draw the frame, not the cube
    bool        m_bInUse;                // +0x4a5
};


// 0x48-byte polygon: four corners, a value and a point list (CGfxSpline in
// GfxCode/GfxSpline.hpp is the same class, and its ctor 0x50e130 lives there; the
// dtor 0x443830 and operator= are compiler-generated).
// CVarArray<SGfxPoly>::Remove is 0x442a90 and Add 0x442c50.
struct SGfxPoly
{
    SGfxPoly();                                          // 0x50e130
    SGfxElem441ce0            m_acCorner[4];   // +0x00
    DWORD                     m_dwUnk30;       // +0x30
    CVarArray<SGfxElem441ce0> m_aPoints;       // +0x34 (simple copy)
};

// 0x68-byte record of m_a2af0: a placed image with its own use of a texture
// frame (CVarArray<SGfxElem4424e0>::Remove is 0x4424e0 and Add 0x442660).
struct SGfxElem4424e0
{
    SGfxElem4424e0();                    // 0x43a1f0
    ~SGfxElem4424e0();                   // 0x43a220
    void MoveTo(int iLeft, int iTop);    // 0x43a260 (placeholder name)

    D3DMATRIX m_sMatrix;                 // +0x00
    CGfxItemBase* m_pcItem;              // +0x40 the item in the picture
    DWORD     uTextureID;                // +0x44 (original name)
    DWORD     m_dwUseId;                 // +0x48 the use to free
    DWORD     m_dwUnk4c;
    DWORD     m_dwUnk50;
    DWORD     m_dwUnk54;
    SRect     m_rcPlace;                 // +0x58
};

// The blocks that show what is at the points of the grid, one of 256
// brightnesses each (0x18ac bytes). Placeholder.
struct SGridMarks
{
    SGridMarks() : m_cBlock(0) {}

    CDxFVFBlock m_cBlock;                                // +0x00
    DWORD       m_dwUnka8;                               // +0xa8
    CVector     m_avRight[256];                          // +0xac by brightness
    CVector     m_avUp[256];                             // +0xcac
};

// What the screen shows of a ship, keyed by its net id. SShipMark in
// DxTgtIcon.hpp is the same record; what is shown is worked out by DrawArena.
class CGfxLinkItem                                       // 0x54 bytes
{
public:
    CGfxLinkItem()
    {
        m_pcShip = NULL;
        m_pcItem = NULL;
        m_bMarked = false;
        m_bNamed = false;
        m_bShowDist = false;
        m_bDot = false;
        m_bUnk10 = false;
        m_bInView = false;
        m_iDist = -1;
        m_bFocus = false;
        m_iWindow = -1;
        m_iPoint = -1;
        m_bWarned = false;
        m_iTimeLeft = 0;
    }
    class CGameShip* m_pcShip;                           // +0x00
    class CGameShipLabel* m_pcItem;                      // +0x04 its label
    bool  m_bMarked;                                     // +0x08 any of the next three
    bool  m_bNamed;                                      // +0x09
    bool  m_bShowDist;                                   // +0x0a
    bool  m_bDot;                                        // +0x0b
    int   m_iDist;                                       // +0x0c
    bool  m_bUnk10;                                      // +0x10 set by CAoAGfx::SetShipFlag
    int   m_iPoint;                                      // +0x14 its place in m_a45ec
    bool  m_bInView;                                     // +0x18
    bool  m_bFocus;                                      // +0x19 the current target
    int   m_iWindow;                                     // +0x1c the target window it is in, 3 and 4 for others, or -1
    bool  m_bWarned;                                     // +0x20
    int   m_iTimeLeft;                                   // +0x24 the warning's
    SShotPrediction m_sLead;                             // +0x28 where to aim
};
typedef CLinkIDList<CGfxLinkItem> CGfxLinkList;     // 0x10 bytes, dtor 0x5293c0

// Objects the constructor creates.

class CDxGunHeatDisplay;                             // DxGunHeatDisplay.hpp
class CDxBillboardMgr;                               // DxBillboard.hpp
class CDxTgtIcon;                                    // DxTgtIcon.hpp
class CDxGunshot;                                    // DxGunshot.hpp
class CDxShotHit;                                    // DxShotHit.hpp
class CDxStarmap;                                    // DxStarBkg.hpp
class CDxTrails;                                        // DxTrails.hpp

class CDxCenterAim;
class CGameShipLabel;

// Direct3D layer as the game extends it. No members; it only gets its own
// vtable (0x595358) and destructor.
class CAoAGfxBase : public CDx7Api
{
};

// how fast the field of view changes, radians a millisecond
#define GFX_FOV_SPEED 0.000872665f

extern float g_fGfxFov;       // 0x5c5030 75 degrees (placeholder name)

class CAoAGfx : public CAoAGfxBase
{
public:
    CAoAGfx();                       // 0x43a2a0
    virtual ~CAoAGfx();              // 0x43aa10
    virtual void ResetSurfaces();    // 0x43ae80

    CGfx50a250* GetAppFont()
    {
#line 162
        AOA_ASSERT(m_pcAppFont);
        return m_pcAppFont;
    }

    CDxTrails* GetTrails() { return m_p45b0; }
    bool GetUnk26e8() const { return m_bUnk26e8; }
    void DrawCursor(int x, int y, bool bScene);   // 0x440d90
    void SetOption4(bool bOn);                 // 0x43e250 login option bit 4 changed
    void SetUnk26eb(bool bOn);                 // 0x43e240
    // room for a picture that is drawn before the rest, NULL without any
    SGfxElem4424e0* AddPreRenderItem(int cx, int cy);   // 0x43e680
    void ClearPicture(bool bZOnly);            // 0x43fac0 (placeholder name)
    void UpdateView(CDx7Api::SView* pView);    // 0x43e310 takes over the camera (placeholder name)
    // the parts of a frame; bScene: with a scene of their own (placeholder names)
    void DrawBackground(bool bScene);          // 0x43fc00 the object "DxSpaceBkgd"
    void DrawStars(bool bScene);               // 0x43fdb0 and the grid marks
    void DrawWorld(bool bScene);               // 0x440110
    void DrawHud(bool bScene);                 // 0x440930
    void DrawPreRendered(bool bScene);         // 0x440c60
    // the ship shown at a point of the screen, or NULL
    class CGameShip* FindShipAt(int iX, int iY);   // 0x440470 (placeholder name)
    void DrawArena(class CArenaInfo* pcArena, CDx7Api::SView* pView);   // 0x43b390
    // the names and distances of the ships that DrawArena marked (placeholder name)
    void DrawShipTexts(class CArenaInfo* pcArena);   // 0x43c260
    DWORD NextText(int& riNext, class CDxTextMgr* pcTextMgr);
    DWORD NextText(int& riNext, class CDxTextMgr* pcTextMgr, const char* pcText);   // inline in AoA_Gfx.cpp
    void AddShipLabel(class CObjectSystems* pcSystems, CGameShipLabel* pcLabel);   // 0x440fd0
    void AddZone(const CGfxBox* pcBox);        // 0x441090 (placeholder name)
    void DrawZones();                          // 0x4411f0 (placeholder name)
    void SetShipFlag(class CGameShip* pcShip, bool bOn);   // 0x43b350 (placeholder name)
    // widens the near/far range to include fNear..fFar, then keeps it sane
    void ExtendRange(float fNear, float fFar);   // 0x43cbe0 (placeholder name)
    // shows iValue bottom left with the first text of m_a2ca4 (when it changes)
    void ShowCounter(DWORD dwUnused1, DWORD dwUnused2, int iValue);   // 0x440f60 (placeholder name)
    // draws pre-rendered items and billboards on their textures
    void UpdateRenderElements(bool bScene);    // 0x43e850
    // the iIndex'th m_a2af0 record, NULL past the end
    SGfxElem4424e0* GetUnk2af0(int iIndex);    // 0x43e820 (placeholder name)
    void CaptureScreenImage(const char* pcFile);   // 0x441300 as a TGA file
    // detaches m_p2c94 from the gunshot manager
    void ClearGunshotNotify();                 // 0x43cc90 (placeholder name)
    class CDxMeshMgr* GetMeshMgr();            // 0x441a90 (placeholder name)
    // resets the projection and hands the new view distance to the parts that draw
    void ResetProjection();                    // 0x43e280 (placeholder name)
    void CaptureScreen(const char* pcFile);    // 0x441300 (placeholder name)
    class CGameShip* PickShip(int iX, int iY);  // 0x440470 the nearest one drawn at a point (placeholder name)
    class CGameShip* GetPickedShip();          // 0x440570 (placeholder name)
    // re-makes the name text of pcShip's tag, if it has one
    void UpdateShipName(class CGameShip* pcShip);   // 0x43b140 (placeholder name)
    // the ships it draws (placeholder names)
    void AddShip(class CGameShip* pcShip);                  // 0x43aeb0
    void SetupShip(class CGameShip* pcShip, bool bSelf);    // 0x43afe0
    void RemoveShip(class CGameShip* pcShip);               // 0x43b1b0
    // the tag of a ship, or NULL (placeholder name)
    SGfxElem465d00* GetShipTag(DWORD dwShipId)
    {
        for (unsigned int i = 0; i < m_a2cb8.GetCount(); i++)
            if (m_a2cb8[i].m_dwShipId == dwShipId)
                return &m_a2cb8[i];
        return NULL;
    }
    // the place of a ship's tag in m_a2cb8, -1 without one (placeholder name)
    int FindShipTag(DWORD dwShipId)
    {
        for (int i = 0; i < (int)m_a2cb8.m_uCount; i++)
            if (m_a2cb8.m_pacList[i].m_dwShipId == dwShipId)
                return i;
        return -1;
    }

    D3DMATRIX                       m_sViewMatrix;            // +0x2660
    CVector                         m_vCamPos;                // +0x26a0
    CVector                         m_vCamDir;                // +0x26ac
    CVector                         m_vCamRight;              // +0x26b8
    BYTE                            m_abUnrecovered1[0x10];   // +0x26c4
    CVarArray<CGfxElem26d4>         m_a26d4;                  // +0x26d4
    bool                            m_bUnk26e8;               // +0x26e8
    bool                            m_bUnk26e9;
    bool                            m_bUnk26ea;
    bool                            m_bUnk26eb;
    bool                            m_bZones;                 // +0x26ec there are some
    bool                            m_bShowZones;             // +0x26ed
    BYTE                            m_byOption4;              // +0x26ee login option bit 4, if the device allows it
    bool                            m_bUnk26ef;
    bool                            m_bUnk26f0;
    bool                            m_bUnk26f1;
    bool                            m_bUnk26f2;
    bool                            m_bUnk26f3;
    CVarArray<CGfxZone>             m_aZones;                 // +0x26f4
    CGfxList                        m_acLists[3];             // +0x2708
    SGfxColor                       m_cColor;                 // +0x2840
    DWORD                           m_dwUnk2844;              // +0x2844
    CGfxList                        m_cList2848;              // +0x2848
    CDxSurface                      m_c28b0;                  // +0x28b0
    CGfxList                        m_cList2a18;              // +0x2a18
    CGfxList                        m_cList2a80;              // +0x2a80
    BYTE                            m_abUnrecovered2[4];      // +0x2ae8
    DWORD                           m_dwUnk2aec;              // +0x2aec a texture
    CSimpleVarArray<SGfxElem4424e0> m_a2af0;                  // +0x2af0
    CSimpleVarArray<SGfxElem41ea50> m_a2b04;                  // +0x2b04
    CSimpleVarArray<SGfxElem41ea50> m_a2b18;                  // +0x2b18
    float                           m_afUnk2b2c[2];           // +0x2b2c
    DWORD                           m_dwUnk2b34;              // +0x2b34 the texture of m_a2af0
    DWORD                           m_dwUnk2b38;              // +0x2b38 the next number in m_a2af0
    DWORD                           m_dwLight;                // +0x2b3c its number in m_pcLightMgr
    CGfxList                        m_cList2b40;              // +0x2b40
    CGfxList                        m_cList2ba8;              // +0x2ba8
    CGridView                       m_c2c10;                  // +0x2c10
    SRect                           m_rcCursor;               // +0x2c78 its picture, from the point it is at
    CDxBillboardMgr*                m_p2c88;                  // +0x2c88
    CDxTgtIcon*                     m_p2c8c;                  // +0x2c8c
    CDxGunshot*                     m_p2c90;                  // +0x2c90
    CDxShotHit*                     m_p2c94;                  // +0x2c94
    CDxStarmap*                     m_pcDxStarmap;            // +0x2c98
    CDxGunHeatDisplay*                     m_p2c9c;                  // +0x2c9c
    CDxCenterAim*              m_pWarning;               // +0x2ca0
    CSimpleVarArray<SGfxElem41ea50> m_a2ca4;                  // +0x2ca4
    CSimpleVarArray<SGfxElem465d00> m_a2cb8;                  // +0x2cb8
    DWORD                           m_dwUnk2ccc;              // +0x2ccc
    DWORD                           m_dwUnk2cd0;              // +0x2cd0
    DWORD                           m_dwUnk2cd4;              // +0x2cd4
    CVarArray<SGfxPoly>             m_a2cd8;                  // +0x2cd8
    CVarArray<CGfxList>             m_a2cec;                  // +0x2cec
    SGridMarks                      m_sMarks;                 // +0x2d00
    DWORD                           m_dwUnk45ac;              // +0x45ac
    CDxTrails*                      m_p45b0;                  // +0x45b0
    CWinMgr                         m_cWinMgr;                // +0x45b4
    CGfx50a250*                     m_pcAppFont;            // +0x45d4
    CPointProjector*                m_pcProjector;            // +0x45d8
    CGfxLinkList                      m_c45dc;                  // +0x45dc
    CSimpleVarArray<SGfxElem441ce0> m_a45ec;                  // +0x45ec
    CShotPredictor                  m_cPredictor;                 // +0x4600
    CVarArray<SGfxElem41ea50>       m_cMarkColors;            // +0x4610 by brightness
    CStarMap*                       m_pcStarMap;              // +0x4624
    CGfxList                        m_cList4628;              // +0x4628
    DWORD                           m_dwUnk4690;              // +0x4690
};

#endif
