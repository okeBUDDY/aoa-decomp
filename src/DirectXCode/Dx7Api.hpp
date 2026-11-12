// Direct3D 7 wrapper (DirectXCode\Dx7Api.cpp, 0x519000-0x51c000). Only what
// callers need so far; names are placeholders.
#ifndef DX7API_HPP
#define DX7API_HPP

#include "Dx3DSurface.hpp"
#include "DxSurface.hpp"
#include "../UtilCode/Str.hpp"
#include "../UtilCode/VarArray.hpp"
#include "../UtilCode/PtrDList.hpp"
#include "../UtilCode/LinkList.hpp"
#include "DxFVF.hpp"

class CDxImageMgr;                       // DxImageMgr.cpp
class CDxTextMgr;                        // DxTextMgr.cpp

class CDxImageMgr
{
public:
    virtual void Unknown0();
    virtual void SetTexture(DWORD dwHandle, int iArg1, int iArg2);   // slot 1
    void Restore();                      // 0x534520
    int  Select(const char* pcFile);       // 0x533f00 opens an image archive
};

// One glyph of a font (0x18 bytes).
struct SDxGlyph
{
    BYTE m_abUnrecovered[0x10];
    int  m_iWidth;                       // +0x10
    int  m_iHeight;                      // +0x14
};

// A frame of a texture (DxTex.cpp); only the first word is read so far.
struct SDxTexFrame
{
    DWORD m_dwHandle;                    // +0x00
    BYTE  m_abUnrecovered[0x38];
    CDxSurface* m_pcSurface;             // +0x3c the frame's surface
};

// A texture with frames (DxTex.cpp, ctor 0x54e3f0, 0x58 bytes, vtable 0x59f57c).
class CDxTex
{
public:
    CDxTex();                            // 0x54e3f0
    virtual ~CDxTex();

    // frame by ID, 0 = the current one
    SDxTexFrame* GetFrame(DWORD dwId);   // 0x54e800
    // source rectangle of frame dwId, 0 = the current one
    RECT* GetFrameRect(DWORD dwId);      // 0x54ece0
    // makes frame dwId (0 = the current one) the stage 0 texture
    void Select(DWORD dwId);             // 0x54e6f0
    // resizes the texture area to cx by cy
    void Resize(int cx, int cy, int iArg);   // 0x54eeb0
    // whole-texture rectangle of frame dwId, 0 = the current one
    RECT* GetTextureRect(DWORD dwId);    // 0x54ed40

    DWORD m_dwUnk04;                     // +0x04
    DWORD m_dwUnk08;                     // +0x08
    bool  m_bUnk0c;                      // +0x0c
    DWORD m_adwUnk10[7];                 // +0x10
    CVarArray<DWORD> m_cUnk2c;           // +0x2c simple copy, sized to 4 and zeroed
    DWORD m_dwUnk40;                     // +0x40
    DWORD m_dwUnk44;                     // +0x44
    DWORD m_dwUnk48;                     // +0x48
    bool  m_bUnk4c;                      // +0x4c
    DWORD m_dwUnk50;                     // +0x50
    DWORD m_dwUnk54;                     // +0x54
};

// A text string the manager keeps on a surface. Placeholder layout.
class CDxTextItem : public CDxTex
{
public:
    virtual ~CDxTextItem();

    CStr  m_cText;                       // +0x58 the string shown
    union
    {
        DWORD m_adwInfo[2];              // +0x64 returned by CDxTextMgr::GetInfo
        SIZE  m_size;                    // +0x64 measured size of m_cText
    };
    int   m_iFont;                       // +0x6c index into CDxTextMgr::m_cFonts
    union
    {
        DWORD m_adwUnk70[4];             // +0x70
        float m_afUV[4];                 // +0x70 texture coordinates: u0, v0, u1, v1
    };
    unsigned int m_dwId;                 // +0x80
    int   m_iNumber;                     // +0x84 the value shown by SetNumber
    BYTE  m_bUnk88;                      // +0x88
    bool  m_bLayered;                    // +0x89 drawn from the layer lists, not batched at once
    BYTE  m_abPad8a[2];
    int   m_iRefs;                       // +0x8c
};

// One string placed on a layer for drawing (placeholder name and layout).
struct SDxTextDraw
{
    DWORD     m_dwTextId;                // +0x00 the CDxTextItem's m_dwId
    DWORD     m_dwColor;                 // +0x04
    RECT      m_rc;                      // +0x08 screen rectangle
    int       m_iFilter;                 // +0x18 0 = point sampled, 1 = linear
};

// Render state cache (0x2c bytes; Set 0x53eff0 skips unchanged values).
class CDxRenderStates
{
public:
    void Set(D3DRENDERSTATETYPE eState, DWORD dwValue);   // 0x53eff0
    BYTE m_abUnrecovered[0x2c];
};

// What CDxTextMgr draws onto (SetTargets' first argument). Placeholder.
struct SDxTextTarget
{
    BYTE           m_abUnrecovered[0x188];
    CDxStageStates m_cStageStates;       // +0x188
};

// What CDxTextMgr::GetTextInfo fills in.
struct SDxTextInfo
{
    DWORD m_adwInfo[2];                  // +0x00 the item's m_adwInfo
    DWORD m_adwUnk08[4];                 // +0x08 the item's m_adwUnk70
    DWORD m_dwFrame;                     // +0x18 handle of the item's current frame
};

// A font (0x48 bytes): glyph metrics and the strings drawn with it.
struct SDxFont
{
    BYTE      m_abUnrecovered[0x1c];
    int       m_iSpacing;                // +0x1c gap between glyphs
    BYTE      m_abUnrecovered1[0x10];
    SDxGlyph* m_pasGlyphs;               // +0x30 128 glyphs
    DWORD     m_dwUnk34;
    CPtrDList< CPtrDNode<CDxTextItem> > m_cItems;   // +0x38
};

class CDxTextMgr
{
public:
    void SetTargets(SDxTextTarget* pTarget, CDxImageMgr* pImageMgr);   // 0x5535f0
    void Restore();                      // 0x553c10
    void RenderText(CDxTextItem* pcItem, bool bArg);   // 0x554540
    void RemoveText(DWORD dwId);         // 0x5543e0
    void SetLayer(int iLayer);           // 0x5534a0
    void AddLayer();                     // 0x5534c0
    void ClearTextSurface(CDxSurface* pcSurface, RECT* prc);   // 0x554680
    void Draw(IDirect3DDevice7* piDevice);   // 0x554b50
    // Places pcItem at *ppt (iAlign 1 = right-aligned, 2 = centred): queued on
    // layer iLayer if the item is layered, else batched straight away.
    void PlaceText(int iLayer, CDxTextItem* pcItem, DWORD dwColor, DWORD dwUnused,
                   POINT* ppt, bool bLinear, int iAlign);   // 0x5541e0
    DWORD CreateText(const char* pcText, int iArg1, int iArg2, int iArg3);   // 0x553e20
    // ID of the text item for pcText, made if there is none (placeholder name)
    DWORD FindText(const char* pcText, int iArg);   // 0x553c90
    // changes the string of item dwId and re-renders it
    void SetText(DWORD dwId, const char* pcText);   // 0x553f60
    // shows iValue ("%d") in item dwId, then places it as PlaceText does
    void PlaceNumber(int iLayer, DWORD dwId, int iValue, DWORD dwColor, DWORD dwUnused,
                     POINT* ppt, bool bLinear, int iAlign);   // 0x554030
    // changes the string of item dwId (if pcText is given), then places it
    void PlaceText(int iLayer, DWORD dwId, const char* pcText, DWORD dwColor, DWORD dwUnused,
                   POINT* ppt, bool bLinear, int iAlign);   // 0x5540e0
    // draws pcText into rc on pcSurface (iAlign 1 = right, 2 = centred)
    void DrawAligned(CStr* pcText, CDxSurface* pcSurface, RECT rc, int iFont, bool bClear,
                     int iAlign);       // 0x5546c0
    void DrawString(CStr* pcText, CDxSurface* pcSurface, RECT* prc, int iFont, int iArg);   // 0x554780
    DWORD* GetInfo(DWORD dwId);          // 0x5534d0
    bool GetTextInfo(DWORD dwId, SDxTextInfo* psRetInfo);   // 0x553530
    void Measure(const char* pcText, int iFont, SIZE* pSize);   // 0x554480
    void Measure(const char* pcText, SDxFont* psFont, SIZE* pSize);   // 0x5544a0

    CPtrDNode<CDxTextItem>* Find(DWORD dwId)
    {
        for (unsigned int i = 0; i < m_cFonts.m_uCount; i++)
        {
            for (CPtrDNode<CDxTextItem>* pcNode = m_cFonts[i].m_cItems.m_pcFirstNode;
                 pcNode != NULL; pcNode = pcNode->m_pcNext)
            {
                CDxTextItem* pcItem = pcNode->m_pcItem;
                if (dwId != 0 && pcItem->m_dwId == dwId)
                    return pcNode;
            }
        }
        return NULL;
    }

    CLinkIDList<CGfxList> m_acBatches[2];   // +0x00 vertex batches by texture, one list per filter
    BYTE                 m_abUnrecovered[0x10];   // +0x20
    CVarArray< CLinkIDList<SDxTextDraw> > m_cLayers;   // +0x30
    int                  m_iLayer;       // +0x44
    SDxTextTarget*       m_pTarget;      // +0x48
    CDxImageMgr*         m_pImageMgr;    // +0x4c
    CVarArray<SDxFont>   m_cFonts;       // +0x50
};

// DirectX error reporter, cdecl (between DxTrails.cpp and MyDialog.cpp).
void DxReportError(HRESULT hr, const char* pcMsg, const char* pcFile, int iLine);   // 0x565330
// Name of a DirectDraw/Direct3D error code, cdecl.
const char* DxErrorString(HRESULT hr);   // 0x564800

class CLogFile;

typedef HRESULT (WINAPI* PFN_DDENUMERATEEX)(LPDDENUMCALLBACKEXA, LPVOID, DWORD);
typedef HRESULT (WINAPI* PFN_DDCREATE)(GUID*, LPDIRECTDRAW*, IUnknown*);
typedef HRESULT (WINAPI* PFN_DDCREATEEX)(GUID*, LPVOID*, REFIID, IUnknown*);

// Late-bound ddraw.dll / dinput.dll entry points (0x5197b0-0x519a40 area).
class CDxDll
{
public:
    bool Load();                             // 0x5197b0
    bool DetectVersion();                    // 0x519830

    PFN_DDENUMERATEEX m_pfnEnumerateEx;      // +0x00 DirectDrawEnumerateExA
    PFN_DDCREATE      m_pfnCreate;           // +0x04 DirectDrawCreate
    PFN_DDCREATEEX    m_pfnCreateEx;         // +0x08 DirectDrawCreateEx
    FARPROC           m_pfnInputCreate;      // +0x0c DirectInputCreateA
    bool              m_bLoaded;             // +0x10
    HMODULE           m_hDDraw;              // +0x14
    HMODULE           m_hDInput;             // +0x18
    int               m_iVersionMinor;       // +0x1c
    int               m_iVersionMajor;       // +0x20
};

// DirectDraw drivers found by DirectDrawEnumerateEx (callback 0x51bac0).
// Its compiler-generated destructor is 0x51a070.
struct CDxDriverList
{
    unsigned int m_uCount;                   // +0x000
    GUID         m_aGuids[8];                // +0x004 (zero GUID = primary driver)
    CStr         m_acNames[8];               // +0x084
    CStr         m_acDescs[8];               // +0x0e4
};

// Display modes found by EnumDisplayModes (callback 0x51bb50).
struct CDxModeList
{
    unsigned int   m_uCount;                 // +0x0000
    DDSURFACEDESC2 m_aModes[50];             // +0x0004
    DWORD          m_dwMaxWidth;             // +0x183c
    DWORD          m_dwMaxHeight;            // +0x1840
    DWORD          m_dwFlags;                // +0x1844 (0x400: accept 16 bpp modes)
};

class CDx7Api
{
public:
    CDx7Api();                           // 0x519b20
    virtual ~CDx7Api();                  // 0x51a0e0 (deleting dtor 0x51a050)
    virtual void Shutdown();             // 0x51a370
    virtual void DestroySurfaces();      // 0x51a3e0
    virtual void ResetSurfaces();        // 0x51a3f0
    virtual void Init();                 // 0x51c010

    bool Setup(int* piMajor, int* piMinor);   // 0x51a440

    // load the DirectX DLLs on first use; a missing DLL or entry point is fatal
    bool CheckDll()
    {
        if (!m_pDll->m_bLoaded)
        {
            m_pDll->Load();
            if (!m_pDll->m_hDDraw)
            {
                ::MessageBox(NULL, "Unable to load DirectX DLL [ddraw.dll]", "Fatal Error", MB_OK);
                return false;
            }
            if (!m_pDll->m_bLoaded)
            {
                ::MessageBox(NULL, "Unable to locate valid Entry Points in [ddraw.dll]", "Fatal Error", MB_OK);
                return false;
            }
        }
        return true;
    }
    void EnumDrivers();
    void EnumModes();                    // 0x51a7e0
    void FillDeviceCombo(HWND hCombo, int iSel);        // 0x51a640
    void FillModeCombo(HWND hCombo, CStr* pcSel);       // 0x51a830
    bool InitDevice(HWND hWnd, int iDevice, int iCoopLevel); // 0x51a9f0 (1 normal, 2 exclusive)
    void SetMode(int iMode);             // 0x51b790
    void SetDisplayMode(DDSURFACEDESC2* pMode);   // 0x51b400
    int  PageFlip(int iArg);             // 0x51ba30
    void Clear();                        // 0x51c180
    int  SelectImage(const char* pcFile);  // 0x51c1c0
    void SetCamera(class CFrame* pcFrame, DWORD dwTime);   // 0x51c1e0
    bool IsActive() { return m_bActive; }

    HWND           m_hWnd;                   // +0x004
    CLogFile*      m_pLog;                   // +0x008
    IDirectDraw7*  m_piDD;                   // +0x00c
    CDxSurface     m_cPrimary;               // +0x010
    CDx3DSurface   m_c3DSurface;             // +0x178 (0x18c bytes)
    BYTE           m_abUnrecovered2[0x28];   // +0x304
    CDxRenderStates m_cRenderStates;         // +0x32c
    CDxDriverList  m_cDrivers;               // +0x358
    CDxModeList    m_cModes;                 // +0x49c filled by EnumModes
    BYTE           m_abUnrecovered3[0x4a8];  // +0x1ce4
    RECT           m_rcClip;                 // +0x218c cursor clip in exclusive mode
    int            m_iDriver;                // +0x219c index into m_cDrivers
    BYTE           m_abUnrecovered3b[0x320]; // +0x21a0
    bool           m_bUnk24c0;               // +0x24c0
    BYTE           m_abUnrecovered3a[3];     // +0x24c1
    bool           m_bFpuSet;                // +0x24c4
    bool           m_bActive;                // +0x24c5
    BYTE           m_abUnrecovered4a[2];     // +0x24c6
    unsigned int   m_uWidth;                 // +0x24c8 display width
    unsigned int   m_uHeight;                // +0x24cc display height
    BYTE           m_abUnrecovered4[0xc];    // +0x24d0
    D3DVECTOR      m_vCamPos;                // +0x24dc camera position (labels scale by distance)
    // +0x24e8: the part the game hands out as its view (the scene's
    // GetViewTarget returns its address). Placeholder.
    struct SView { BYTE m_ab[0xb4]; } m_cView;   // +0x24e8
    int            m_iMode;                  // +0x259c (2 = fullscreen?)
    CDxDll*        m_pDll;                   // +0x25a0
    DWORD          m_dwUnk25a4;              // +0x25a4 handed to the explosion handler (+0x20)
    DWORD          m_dwUnk25a8;              // +0x25a8
    BYTE           m_abUnrecovered5[0xc];    // +0x25ac
    CDxImageMgr*   m_pImageMgr;              // +0x25b8
    CDxTextMgr*    m_pTextMgr;               // +0x25bc
    BYTE           m_abUnrecovered6[0x98];   // +0x25c0
    DWORD          m_dwExplosionArg;         // +0x2658 handed to the explosion handler
    void*          m_pUnk265c;               // +0x265c
};

// Logs a formatted line through pApi's logger as "Log: %s" (0x51ba70).
void DxLog(CDx7Api* pApi, const char* pcFormat, ...);

extern CDx7Api* g_pDx7Api;               // 0x6077b0

#endif
