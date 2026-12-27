// The game's Direct3D layer (original: ..\..\Src\AoAClientCode\AoA_Gfx.hpp;
// AoA_Gfx.cpp, ctor 0x43a2a0, dtor 0x43aa10, sizeof 0x4694). The scene owns it
// as m_pcGfx and publishes it as g_pcGfx.
#ifndef AOA_GFX_HPP
#define AOA_GFX_HPP

#include "Dx7Api.hpp"
#include "DxFVF.hpp"
#include "DxWaveCube.hpp"
#include "DxBox.hpp"
#include "VarArray.hpp"
#include "LinkList.hpp"
#include "AoA_Gunshot.hpp"
#include "GdiFont.hpp"
#include "GfxSpline.hpp"
#include "WinMgr.hpp"
#include "AoA_Grid.hpp"
#include "AoAAssert.hpp"
#include "PointProjection.hpp"
#include "DxWin.hpp"
#include "ShotPredictor.hpp"
#include "StarMap.hpp"

// A ship's name tag (m_cShipTags; CVarArray Remove 0x465d00).
struct SShipNameTag
{
    SShipNameTag()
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

// The size of a placed image.
struct SElemSize
{
    void Set(int iWidth, int iHeight) { cx = iWidth; cy = iHeight; }
    int cx;
    int cy;
};

// 0x68-byte record of m_cPreRenderItems: a placed image with its own use of a texture
// frame (CVarArray<SPlacedImage>::Remove is 0x4424e0 and Add 0x442660).
struct SPlacedImage
{
    SPlacedImage();                    // 0x43a1f0
    ~SPlacedImage();                   // 0x43a220
    void MoveTo(int iLeft, int iTop);    // 0x43a260 (placeholder name)

    D3DMATRIX m_sMatrix;                 // +0x00
    CGfxItemBase* m_pcItem;              // +0x40 the item in the picture
    DWORD     uTextureID;                // +0x44 (original name)
    DWORD     m_dwUseId;                 // +0x48 the use to free
    DWORD     m_dwItemId;
    SElemSize m_sSize;                   // +0x50
    SRect     m_rcPlace;                 // +0x58
};

// Half the width and height of the grid's marks, by brightness. Placeholder.
struct SMarkSides
{
    SMarkSides() {}

    CVector m_avRight[256];              // +0x000
    CVector m_avUp[256];                 // +0xc00
};

// What the screen shows of a ship, keyed by its net id. What is
// shown is worked out by DrawArena, and CDxTgtIcon draws it.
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
        m_bAlwaysShown = false;
        m_bInView = false;
        m_iDist = -1;
        m_bFocus = false;
        m_iWindow = -1;
        m_iPoint = -1;
        m_bWarned = false;
        m_iTimeLeft = 0;
    }
    class CGameShip* m_pcShip;                           // +0x00
    class CGfxObj* m_pcItem;                      // +0x04 its label
    bool  m_bMarked;                                     // +0x08 any of the next three
    bool  m_bNamed;                                      // +0x09
    bool  m_bShowDist;                                   // +0x0a
    bool  m_bDot;                                        // +0x0b
    int   m_iDist;                                       // +0x0c
    bool  m_bAlwaysShown;                                      // +0x10 set by CAOAGfx::SetAlwaysShown
    int   m_iPoint;                                      // +0x14 its place in m_cMarkPoints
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
class CGfxObj;

// Direct3D layer as the game extends it. No members; it only gets its own
// vtable (0x595358) and destructor.
// VTABLE: AOA_2_8_0 0x595358
class CAoAGfxBase : public CDx7Api
{
};

// how fast the field of view changes, radians a millisecond
#define GFX_FOV_SPEED ((float)(3.14159265 * 50.0 / 180.0 / 1000.0))   // 50 degrees a second

extern float g_fGfxFov;       // 0x5c5030 75 degrees (placeholder name)

// VTABLE: AOA_2_8_0 0x595344
class CAOAGfx : public CAoAGfxBase
{
public:
    CAOAGfx();                       // 0x43a2a0
    virtual ~CAOAGfx();              // 0x43aa10
    virtual void ResetSurfaces();    // 0x43ae80

    CGdiFont* GetAppFont()
    {
#line 162
        AOA_ASSERT(m_pcAppFont);
        return m_pcAppFont;
    }

    CDxTrails* GetTrails() { return m_pcTrails; }
    bool IsNebulae() const { return m_bNebulae; }
    void DrawCursor(int x, int y, bool bScene);   // 0x440d90
    void SetBillboarding(bool bOn);                 // 0x43e250 login option bit 4 changed
    void ShowCenterSight(bool bOn);            // 0x43e240
    // room for a picture that is drawn before the rest, NULL without any
    SPlacedImage* AddPreRenderItem(int cx, int cy);   // 0x43e680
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
    void DrawArena(class CAOATarget* pcArena, CDx7Api::SView* pView);   // 0x43b390
    // the names and distances of the ships that DrawArena marked (placeholder name)
    void DrawShipTexts(class CAOATarget* pcArena);   // 0x43c260
    DWORD NextText(int& riNext, class CDxTextMgr* pcTextMgr);
    DWORD NextText(int& riNext, class CDxTextMgr* pcTextMgr, const char* pcText);   // inline in AoA_Gfx.cpp
    void AddShipLabel(class CSceneObj* pcSystems, CGfxObj* pcLabel);                // 0x440fd0
    void AddZone(const CGfxBox* pcBox);        // 0x441090 (placeholder name)
    void DrawZones();                          // 0x4411f0 (placeholder name)
    void SetAlwaysShown(class CGameShip* pcShip, bool bOn);   // 0x43b350 (placeholder name)
    // widens the near/far range to include fNear..fFar, then keeps it sane
    void ExtendRange(float fNear, float fFar);   // 0x43cbe0 (placeholder name)
    // shows iValue bottom left with the first text of m_cHudTexts (when it changes)
    void ShowCounter(DWORD dwUnused1, DWORD dwUnused2, int iValue);   // 0x440f60 (placeholder name)
    // draws pre-rendered items and billboards on their textures
    void UpdateRenderElements(bool bScene);    // 0x43e850
    // the iIndex'th m_cPreRenderItems record, NULL past the end
    SPlacedImage* GetPreRenderItem(int iIndex);         // 0x43e820
    void CaptureScreenImage(const char* pcFile);   // 0x441300 as a TGA file
    // detaches m_pcShotHits from the gunshot manager
    virtual void Shutdown();                   // 0x43cc90 (does not call the base)
    virtual void On3dGfxInitialized();         // 0x43ccc0
    class CDxMeshMgr* GetMeshMgr();            // 0x441a90 (placeholder name)
    // resets the projection and hands the new view distance to the parts that draw
    void ResetProjection();                    // 0x43e280 (placeholder name)
    class CGameShip* GetPickedShip();          // 0x440570 (placeholder name)
    // re-makes the name text of pcShip's tag, if it has one
    void UpdateShipName(class CGameShip* pcShip);   // 0x43b140 (placeholder name)
    // the ships it draws (placeholder names)
    void AddShip(class CGameShip* pcShip);                  // 0x43aeb0
    void SetupShip(class CGameShip* pcShip, bool bSelf);    // 0x43afe0
    void RemoveShip(class CGameShip* pcShip);               // 0x43b1b0
    // the tag of a ship, or NULL (placeholder name)
    SShipNameTag* GetShipTag(DWORD dwShipId)
    {
        for (unsigned int i = 0; i < m_cShipTags.GetCount(); i++)
            if (m_cShipTags[i].m_dwShipId == dwShipId)
                return &m_cShipTags[i];
        return NULL;
    }
    // the place of a ship's tag in m_cShipTags, -1 without one (placeholder name)
    int FindShipTag(DWORD dwShipId)
    {
        for (int i = 0; i < (int)m_cShipTags.m_uCount; i++)
            if (m_cShipTags.m_pacList[i].m_dwShipId == dwShipId)
                return i;
        return -1;
    }

    D3DMATRIX                       m_sViewMatrix;            // +0x2660
    CVector                         m_vCamPos;                // +0x26a0
    CVector                         m_vCamDir;                // +0x26ac
    CVector                         m_vCamRight;              // +0x26b8
    BYTE                            m_abUnrecovered1[0x10];   // +0x26c4
    CVarArray<CGfxElem26d4>         m_a26d4;                  // +0x26d4
    void SetNebulae(bool bOn) { m_bNebulae = bOn; }
    bool                            m_bNebulae;               // +0x26e8
    bool                            m_bShowGrid;
    bool                            m_bShowStars;
    bool                            m_bShowCenterSight;
    bool                            m_bZones;                 // +0x26ec there are some
    bool                            m_bShowZones;             // +0x26ed
    BYTE                            m_byBillboarding;         // +0x26ee login option bit 4, if the device allows it
    bool                            m_bShowTexts;
    bool                            m_bShowTgtIcon;
    bool                            m_bUnk26f1;
    bool                            m_bShowReticle;
    bool                            m_bShowHud;
    CVarArray<CGfxZone>             m_aZones;                 // +0x26f4
    CGfxList                        m_acLists[3];             // +0x2708
    SGfxColor                       m_cColor;                 // +0x2840
    DWORD                           m_dwCursorTexture;        // +0x2844
    CGfxList                        m_cCursorQuad;            // +0x2848
    CDxSurface                      m_cPreRenderZBuffer;      // +0x28b0
    CGfxList                        m_cSight;                 // +0x2a18
    CGfxList                        m_cPicture;               // +0x2a80
    float                           m_fUnk2ae8;               // +0x2ae8 how much smaller than 800 the picture is, in percent
    DWORD                           m_uIconsTextureID;        // +0x2aec (original name)
    CVarArray<SPlacedImage>         m_cPreRenderItems;        // +0x2af0
    CSimpleVarArray<DWORD>          m_cTagTexts;              // +0x2b04
    CSimpleVarArray<DWORD>          m_cTimeTexts;             // +0x2b18
    float                           m_afDepthRange[2];        // +0x2b2c the nearest and the farthest
    DWORD                           m_dwPreRenderTexture;     // +0x2b34 the texture of all
    DWORD                           m_dwNextItemId;           // +0x2b38 the next number in m_cPreRenderItems
    DWORD                           m_dwLight;                // +0x2b3c its number in m_pcLightMgr
    CGfxList                        m_cShieldBar;             // +0x2b40
    CGfxList                        m_cList2ba8;              // +0x2ba8
    CGridView                       m_cDustView;              // +0x2c10
    SRect                           m_rcCursor;               // +0x2c78 its picture, from the point it is at
    CDxBillboardMgr*                m_pcBillboardMgr;         // +0x2c88
    CDxTgtIcon*                     m_pcTgtIcon;              // +0x2c8c
    CDxGunshot*                     m_pcGunshots;             // +0x2c90
    CDxShotHit*                     m_pcShotHits;             // +0x2c94
    CDxStarmap*                     m_pcDxStarmap;            // +0x2c98
    CDxGunHeatDisplay* GetGunHeatDisplay() { return m_pcGunHeatDisplay; }
    CDxGunHeatDisplay*              m_pcGunHeatDisplay;       // +0x2c9c
    CDxCenterAim*                   m_pWarning;               // +0x2ca0
    CSimpleVarArray<DWORD>          m_cHudTexts;              // +0x2ca4
    CSimpleVarArray<SShipNameTag>   m_cShipTags;              // +0x2cb8
    DWORD                           m_dwUnk2ccc;              // +0x2ccc
    DWORD                           m_dwUnk2cd0;              // +0x2cd0
    DWORD                           m_dwUnk2cd4;              // +0x2cd4
    CVarArray<CGfxSpline>           m_cArcs;                  // +0x2cd8
    CVarArray<CGfxList>             m_cArcLines;              // +0x2cec
    // the blocks that show what is at the points of the grid, one of 256 brightnesses each
    CDxFVFBlock                     m_cMarkBlock;             // +0x2d00
    DWORD                           m_dwMarkRects;            // +0x2da8
    SMarkSides                      m_sMarkSides;             // +0x2dac
    DWORD                           m_dwStarTexture;          // +0x45ac
    CDxTrails*                      m_pcTrails;               // +0x45b0
    CWinMgr                         m_cWinMgr;                // +0x45b4
    CGdiFont*                       m_pcAppFont;              // +0x45d4
    CPointProjection*               m_pcProjector;            // +0x45d8
    CGfxLinkList                    m_cShipMarks;             // +0x45dc
    CSimpleVarArray<CVector>        m_cMarkPoints;            // +0x45ec the places of the marked ships on the screen
    CShotPredictor                  m_cPredictor;             // +0x4600
    CVarArray<DWORD>                m_cMarkColors;            // +0x4610 by brightness
    CStarMap*                       m_pcStarMap;              // +0x4624
    CGfxList                        m_cCrossHair;             // +0x4628
    DWORD                           m_dwReticle;              // +0x4690
};

#endif
