// The game's Direct3D layer (original: ..\..\Src\AoAClientCode\AoA_Gfx.hpp;
// AoA_Gfx.cpp, ctor 0x43a2a0, dtor 0x43aa10, sizeof 0x4694). The scene owns it
// as m_pcGfx and publishes it as g_pDx7Api. Member and helper class names are
// placeholders named after their offsets or constructor addresses.
#ifndef AOA_GFX_HPP
#define AOA_GFX_HPP

#include "../DirectXCode/Dx7Api.hpp"
#include "../DirectXCode/DxFVF.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/LinkList.hpp"
#include "../AoAIncludeCode/AoA_Gunshot.hpp"

// A CVarArray that copies with memcpy from the start.
template <class T>
class CSimpleVarArray : public CVarArray<T>
{
public:
    CSimpleVarArray() { m_bSimpleCopy = true; }
};

// Element types of the arrays below. Only their identity matters so far: each
// one gets its own CVarArray<T>::Remove (0x41ea50, 0x441c10, 0x441ce0, ...).
// A ship's name tag (m_a2cb8; CVarArray Remove 0x465d00).
struct SGfxElem465d00
{
    DWORD m_dwUnk00;     // +0x00
    DWORD m_dwShipId;    // +0x04 the ship's net id
    DWORD m_dwTextId;    // +0x08 text item of the name
    DWORD m_adwUnk0c[2]; // +0x0c
};
struct SGfxElem443260 { DWORD m_adw[6]; };
class  CGfxElem26d4   { public: virtual ~CGfxElem26d4(); };
class  CGfxElem26f4   { public: ~CGfxElem26f4(); BYTE m_ab[0x4a8]; };   // 0x4a8 bytes, dtor 0x443420


// 0x48-byte polygon: four corners, a value and a point list (ctor 0x50e130 lives
// in another obj; the dtor 0x443830 and operator= are compiler-generated).
// CVarArray<SGfxPoly>::Remove is 0x442a90 and Add 0x442c50.
struct SGfxPoly
{
    SGfxPoly();                                          // 0x50e130
    SGfxElem441ce0            m_acCorner[4];   // +0x00
    DWORD                     m_dwUnk30;       // +0x30
    CVarArray<SGfxElem441ce0> m_aPoints;       // +0x34 (simple copy)
};

// 0x68-byte record of m_a2af0: three small arrays (implicit dtor 0x43a960;
// CVarArray<SGfxElem4424e0>::Remove is 0x4424e0).
struct SGfxElem4424e0
{
    DWORD                     m_dwUnk00;   // +0x00
    CVarArray<SGfxElem41ea50> m_a04;       // +0x04
    CVarArray<SGfxElem41ea50> m_a18;       // +0x18
    CVarArray<SGfxElem41ea50> m_a2c;       // +0x2c
    BYTE                      m_abUnrecovered[0x28];   // +0x40
};

// A colour whose alpha starts opaque.
struct SGfxColor
{
    SGfxColor() { m_ucAlpha = 0xff; }
    BYTE m_ucRed, m_ucGreen, m_ucBlue, m_ucAlpha;
};

class CGfx548660                                         // 0x168 bytes
{
public:
    CGfx548660();                                        // 0x548660
    ~CGfx548660();                                       // 0x548740
    virtual void Unknown0();
    virtual void Release();                              // slot 1
    // the surface Reset (0x54a7d0 is CDxSurface::Reset; this is probably a surface)
    bool Reset(int iArg1, int iArg2);
    BYTE m_abUnrecovered[0x164];
};

class CGfx443b20                                         // 0x78 bytes
{
public:
    CGfx443b20();                                        // 0x443b20
    ~CGfx443b20();                                       // 0x443b60
    void SetViewDist(float fDist) { m_fViewDist = fDist; m_bUnk00 = true; }
    bool  m_bUnk00;                                      // +0x00
    float m_fViewDist;                                   // +0x04 copy of the 3D surface's
    BYTE  m_abUnrecovered[0x70];
};

class CGfx441f50                                         // 0x34 bytes
{
public:
    ~CGfx441f50();                                       // 0x441f50
    BYTE m_abUnrecovered[0x34];
};

class CGfx52c7c0                                         // 0x18ac bytes
{
public:
    CGfx52c7c0(int iArg);                                // 0x52c7c0
    BYTE                      m_abUnrecovered0[0x10];    // +0x00
    CGfx441f50                m_c10;                     // +0x10
    CVarArray<SGfxElem41ea50> m_a44;                     // +0x44
    CVarArray<SGfxElem441c10> m_a58;                     // +0x58
    CVarArray<SGfxElem441ce0> m_a6c;                     // +0x6c
    BYTE                      m_abUnrecovered1[0x182c];  // +0x80
};

// Item type of the gfx's ID lists (unrecovered).
// An entry keyed by a ship's net id (placeholder layout).
class CGfxLinkItem
{
public:
    BYTE m_abUnrecovered[0x10];
    bool m_bUnk10;                                       // +0x10 set by CAoAGfx::SetShipFlag
};
typedef CLinkIDList<CGfxLinkItem> CGfxLinkList;     // 0x10 bytes, dtor 0x5293c0

class CGfx4c4390                                         // 0x10 bytes
{
public:
    CGfx4c4390();                                        // 0x4c4390
    BYTE m_abUnrecovered[0x10];
};

// Objects the constructor creates.
class CGfx47c2f0 { public: CGfx47c2f0(); float m_fViewDist; BYTE m_ab[0x14]; };   // 0x47c2f0
class CGfx50a250 { public: CGfx50a250(); CGfx50a250(const char* pcName, int iSize, int iWeight); ~CGfx50a250(); void Unknown50a430(unsigned long dwArg); BYTE m_ab[0x43c]; };  // 0x50a250 / (name, size, weight) 0x50a300 / 0x50a400 / 0x50a430
class CGfx52fd60                                         // 0x52fd60
{
public:
    CGfx52fd60();
    virtual ~CGfx52fd60();
    virtual void Unknown1();  virtual void Unknown2();  virtual void Unknown3();
    virtual void Unknown4();  virtual void Unknown5();  virtual void Unknown6();
    virtual void Unknown7();  virtual void Unknown8();  virtual void Unknown9();
    virtual void Unknown10(); virtual void Unknown11(); virtual void Unknown12();
    virtual void Place(int x, int y, int iArg);         // slot 13
    BYTE m_ab[0x15c];
};
class CGfx51ca50 { public: CGfx51ca50(); ~CGfx51ca50(); void Init(class CAoAGfx* pcGfx); void Restore(); BYTE m_ab[0x2c]; };   // Restore 0x51cb30   // 0x51ca50 / 0x51ca80, Init 0x51d630
class CGfx5561e0 { public: CGfx5561e0(); virtual ~CGfx5561e0(); BYTE m_ab[0x340]; };   // 0x5561e0
class CGfx531700 { public: CGfx531700(); virtual ~CGfx531700(); BYTE m_ab[0x74]; };    // 0x531700
// 0x53f800; its gunshot listener base sits at +0x58
class CGfx53f800Base { public: virtual ~CGfx53f800Base(); BYTE m_ab[0x54]; };
class CGfx53f800 : public CGfx53f800Base, public CGunshotNotify
{
public:
    CGfx53f800();
    virtual ~CGfx53f800();
    BYTE m_ab5c[0x28];
};
class CDxStarmap { public: CDxStarmap(); ~CDxStarmap(); BYTE m_ab[0x1c]; };             // 0x548380 / 0x548450
class CGfx55de10 { public: CGfx55de10(); BYTE m_ab0[8]; CGfxLinkList m_c08; };            // 0x55de10

class CStarMap                                           // 0x40 bytes
{
public:
    CStarMap()
    {
        m_dwUnk3c = 0;
        m_dwUnk2c = 0;
        m_dwUnk30 = 0;
        m_dwUnk34 = 0;
        m_dwUnk38 = 0;
        m_fViewDist = 0;
    }
    float                           m_fViewDist; // +0x00
    CSimpleVarArray<SGfxElem443260> m_a04;       // +0x04
    CSimpleVarArray<SGfxElem443260> m_a18;       // +0x18
    DWORD m_dwUnk2c, m_dwUnk30, m_dwUnk34, m_dwUnk38, m_dwUnk3c;
};

class CWarningIndicator;
class CGameShipLabel;

// Direct3D layer as the game extends it. No members; it only gets its own
// vtable (0x595358) and destructor.
class CAoAGfxBase : public CDx7Api
{
};

extern float g_fGfxFov;       // 0x5c5030 75 degrees (placeholder name)
extern DWORD g_dwDxOptions;   // 0x6077b8 bit 1 allows option 4 (placeholder name)

class CAoAGfx : public CAoAGfxBase
{
public:
    CAoAGfx();                       // 0x43a2a0
    virtual ~CAoAGfx();              // 0x43aa10
    virtual void ResetSurfaces();    // 0x43ae80

    void DrawCursor(int x, int y, int iArg);   // 0x440d90
    void SetOption4(bool bOn);                 // 0x43e250 login option bit 4 changed
    void SetUnk26eb(bool bOn);                 // 0x43e240
    int  CheckTargetSize(int iWidth, int iHeight);  // 0x43e680 can a target window this size be drawn
    void Unknown43fac0(int iArg);              // 0x43fac0
    void DrawRadar(CDx7Api::SView* pView);                   // 0x43e310
    void DrawArena(class CArenaInfo* pcArena, CDx7Api::SView* pView);   // 0x43b390
    void AddShipLabel(class CShipSystems* pcSystems, CGameShipLabel* pcLabel);   // 0x440fd0
    void AddId(DWORD dwId);                    // 0x441090
    void SetShipFlag(class CGameShip* pcShip, bool bOn);   // 0x43b350 (placeholder name)
    // widens the near/far range to include fNear..fFar, then keeps it sane
    void ExtendRange(float fNear, float fFar);   // 0x43cbe0 (placeholder name)
    // shows iValue bottom left with the first text of m_a2ca4 (when it changes)
    void ShowCounter(DWORD dwUnused1, DWORD dwUnused2, int iValue);   // 0x440f60 (placeholder name)
    // the iIndex'th m_a2af0 record, NULL past the end
    SGfxElem4424e0* GetUnk2af0(int iIndex);    // 0x43e820 (placeholder name)
    // detaches m_p2c94 from the gunshot manager
    void ClearGunshotNotify();                 // 0x43cc90 (placeholder name)
    DWORD GetUnk25a8();                        // 0x441a90 (placeholder name)
    // resets the projection and hands the new view distance to the parts that draw
    void ResetProjection();                    // 0x43e280 (placeholder name)
    // re-makes the name text of pcShip's tag, if it has one
    void UpdateShipName(class CGameShip* pcShip);   // 0x43b140 (placeholder name)

    BYTE                            m_abUnrecovered0[0x58];   // +0x2660
    float                           m_afUnk26b8[3];           // +0x26b8
    BYTE                            m_abUnrecovered1[0x10];   // +0x26c4
    CVarArray<CGfxElem26d4>         m_a26d4;                  // +0x26d4
    bool                            m_bUnk26e8;               // +0x26e8
    bool                            m_bUnk26e9;
    bool                            m_bUnk26ea;
    bool                            m_bUnk26eb;
    bool                            m_bUnk26ec;
    bool                            m_bUnk26ed;
    BYTE                            m_byOption4;              // +0x26ee login option bit 4, if the device allows it
    bool                            m_bUnk26ef;
    bool                            m_bUnk26f0;
    bool                            m_bUnk26f1;
    bool                            m_bUnk26f2;
    bool                            m_bUnk26f3;
    CVarArray<CGfxElem26f4>         m_a26f4;                  // +0x26f4
    CGfxList                        m_acLists[3];             // +0x2708
    SGfxColor                       m_cColor;                 // +0x2840
    DWORD                           m_dwUnk2844;              // +0x2844
    CGfxList                        m_cList2848;              // +0x2848
    CGfx548660                      m_c28b0;                  // +0x28b0
    CGfxList                        m_cList2a18;              // +0x2a18
    CGfxList                        m_cList2a80;              // +0x2a80
    BYTE                            m_abUnrecovered2[8];      // +0x2ae8
    CSimpleVarArray<SGfxElem4424e0> m_a2af0;                  // +0x2af0
    CSimpleVarArray<SGfxElem41ea50> m_a2b04;                  // +0x2b04
    CSimpleVarArray<SGfxElem41ea50> m_a2b18;                  // +0x2b18
    float                           m_afUnk2b2c[3];           // +0x2b2c
    DWORD                           m_dwUnk2b38;              // +0x2b38
    BYTE                            m_abUnrecovered3[4];      // +0x2b3c
    CGfxList                        m_cList2b40;              // +0x2b40
    CGfxList                        m_cList2ba8;              // +0x2ba8
    CGfx443b20                      m_c2c10;                  // +0x2c10
    CGfx51ca50*                     m_p2c88;                  // +0x2c88
    CGfx5561e0*                     m_p2c8c;                  // +0x2c8c
    CGfx531700*                     m_p2c90;                  // +0x2c90
    CGfx53f800*                     m_p2c94;                  // +0x2c94
    CDxStarmap*                     m_pcDxStarmap;            // +0x2c98
    CGfx52fd60*                     m_p2c9c;                  // +0x2c9c
    CWarningIndicator*              m_pWarning;               // +0x2ca0
    CSimpleVarArray<SGfxElem41ea50> m_a2ca4;                  // +0x2ca4
    CSimpleVarArray<SGfxElem465d00> m_a2cb8;                  // +0x2cb8
    DWORD                           m_dwUnk2ccc;              // +0x2ccc
    DWORD                           m_dwUnk2cd0;              // +0x2cd0
    DWORD                           m_dwUnk2cd4;              // +0x2cd4
    CVarArray<SGfxPoly>             m_a2cd8;                  // +0x2cd8
    CVarArray<CGfxList>             m_a2cec;                  // +0x2cec
    CGfx52c7c0                      m_c2d00;                  // +0x2d00
    DWORD                           m_dwUnk45ac;              // +0x45ac
    CGfx55de10*                     m_p45b0;                  // +0x45b0
    CWinMgr                         m_cWinMgr;                // +0x45b4
    CGfx50a250*                     m_p45d4;                  // +0x45d4
    CGfx47c2f0*                     m_p45d8;                  // +0x45d8
    CGfxLinkList                      m_c45dc;                  // +0x45dc
    CSimpleVarArray<SGfxElem441ce0> m_a45ec;                  // +0x45ec
    CGfx4c4390                      m_c4600;                  // +0x4600
    CVarArray<SGfxElem41ea50>       m_a4610;                  // +0x4610
    CStarMap*                       m_pcStarMap;              // +0x4624
    CGfxList                        m_cList4628;              // +0x4628
    DWORD                           m_dwUnk4690;              // +0x4690
};

#endif
