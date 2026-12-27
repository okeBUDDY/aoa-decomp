// DirectDraw structures and error codes as text for the log (DirectXCode,
// 0x563530-0x564dbf; no assert names the file).
#include "Str.hpp"
#include "WinTypes.hpp"
#include "DxErrorString.hpp"

#define TEXT_ROOM       0x1000

static inline int CountBits(DWORD dwMask)
{
    int iBits = 0;
    for (unsigned int i = 0; i < 32; i++)
        if (dwMask & (1 << i))
            iBits++;
    return iBits;
}

// (used once: one more inline call is what keeps the last CStr calls of
// DxCapsString out of line)
static inline void AddWord(CStr* pcText, const char* pcWord)
{
    pcText->Format("%s %s", pcText->Str(), pcWord);
}

// FUNCTION: AOA_2_8_0 0x563530
// ?DxDriverString@@YAPBDPAVCStr@@PBUtagDDDEVICEIDENTIFIER2@@@Z
const char* DxDriverString(CStr* pcText, const DDDEVICEIDENTIFIER2* psId)
{
    if (pcText->IsEmpty())
        pcText->Reserve(TEXT_ROOM);
    pcText->Empty();
    *pcText = "";
    pcText->Format("%sDriver(%s) : (%s)\n", pcText->Str(), psId->szDriver, psId->szDescription);
    WORD wProduct = HIWORD(psId->liDriverVersion.HighPart);
    WORD wVersion = LOWORD(psId->liDriverVersion.HighPart);
    WORD wSubVersion = HIWORD(psId->liDriverVersion.LowPart);
    WORD wBuild = LOWORD(psId->liDriverVersion.LowPart);
    pcText->Format("%s Product(%d) Version(%d.%d) Build(%d)\n", pcText->Str(), wProduct, wVersion, wSubVersion,
        wBuild);
    pcText->Format("%s VenderID(0x%x) DeviceID(%x) SubSysID(0x%x) Revision(%x) WHQL(%x)\n", pcText->Str(),
        psId->dwVendorId, psId->dwDeviceId, psId->dwSubSysId, psId->dwRevision, psId->dwWHQLLevel);
    return pcText->Str();
}

// The two for the older structures DDSURFACEDESC and DDSCAPS: nothing calls them, so the linker leaves them out. That the
// original had them shows in the order of its texts: "ZBuffer(%d)" lies between those of DxSurfaceString, where only
// DDSURFACEDESC has a depth, and the words of dwCaps lie in front of those of dwCaps2.
const char* DxCapsString(CStr* pcText, const DDSCAPS* psCaps);

const char* DxSurfaceString(CStr* pcText, const DDSURFACEDESC* psDesc)
{
    if (pcText->IsEmpty())
        pcText->Reserve(TEXT_ROOM);
    pcText->Empty();
    *pcText = "";
    if (psDesc->lpSurface)
        pcText->Format("%s SurfacePointer(0x%.8X)", pcText->Str(), psDesc->lpSurface);
    if (psDesc->dwFlags & (DDSD_HEIGHT | DDSD_WIDTH | DDSD_PITCH))
        pcText->Format("%s size(%dx%d %d)", pcText->Str(), psDesc->dwWidth, psDesc->dwHeight, psDesc->lPitch);
    if (psDesc->dwFlags & DDSD_REFRESHRATE)
        pcText->Format("%s RefreshRate(%d)", pcText->Str(), psDesc->dwRefreshRate);
    if (psDesc->dwFlags & DDSD_ZBUFFERBITDEPTH)
        pcText->Format("%s ZBuffer(%d)", pcText->Str(), psDesc->dwZBufferBitDepth);
    if (psDesc->dwFlags & DDSD_ALPHABITDEPTH)
        pcText->Format("%s AlphaBitDepth(%d)", pcText->Str(), psDesc->dwAlphaBitDepth);
    if (psDesc->dwFlags & DDSD_BACKBUFFERCOUNT)
        pcText->Format("%s BackBufferCount(%d)", pcText->Str(), psDesc->dwBackBufferCount);
    if (psDesc->dwFlags & DDSD_MIPMAPCOUNT)
        pcText->Format("%s MipMapCount(%d)", pcText->Str(), psDesc->dwMipMapCount);
    CStr cPart;
    if (psDesc->dwFlags & DDSD_PIXELFORMAT)
        pcText->Format("%s PixelFormat(%s)", pcText->Str(), DxFormatString(&cPart, &psDesc->ddpfPixelFormat));
    if (psDesc->dwFlags & DDSD_CAPS)
        pcText->Format("%s Caps(%s)", pcText->Str(), DxCapsString(&cPart, &psDesc->ddsCaps));
    if (psDesc->dwFlags & DDSD_CKDESTBLT)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKDESTBLT");
    if (psDesc->dwFlags & DDSD_CKDESTOVERLAY)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKDESTOVERLAY");
    if (psDesc->dwFlags & DDSD_CKSRCBLT)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKSRCBLT");
    if (psDesc->dwFlags & DDSD_CKSRCOVERLAY)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKSRCOVERLAY");
    return pcText->Str();
}

// FUNCTION: AOA_2_8_0 0x563660
// ?DxSurfaceString@@YAPBDPAVCStr@@PBU_DDSURFACEDESC2@@@Z
const char* DxSurfaceString(CStr* pcText, const DDSURFACEDESC2* psDesc)
{
    if (pcText->IsEmpty())
        pcText->Reserve(TEXT_ROOM);
    pcText->Empty();
    *pcText = "";
    if (psDesc->lpSurface)
        pcText->Format("%s SurfacePointer(0x%.8X)", pcText->Str(), psDesc->lpSurface);
    if (psDesc->dwFlags & (DDSD_HEIGHT | DDSD_WIDTH | DDSD_PITCH))
        pcText->Format("%s size(%dx%d %d)", pcText->Str(), psDesc->dwWidth, psDesc->dwHeight, psDesc->lPitch);
    if (psDesc->dwFlags & DDSD_REFRESHRATE)
        pcText->Format("%s RefreshRate(%d)", pcText->Str(), psDesc->dwRefreshRate);
    if (psDesc->dwFlags & DDSD_ALPHABITDEPTH)
        pcText->Format("%s AlphaBitDepth(%d)", pcText->Str(), psDesc->dwAlphaBitDepth);
    if (psDesc->dwFlags & DDSD_BACKBUFFERCOUNT)
        pcText->Format("%s BackBufferCount(%d)", pcText->Str(), psDesc->dwBackBufferCount);
    if (psDesc->dwFlags & DDSD_MIPMAPCOUNT)
        pcText->Format("%s MipMapCount(%d)", pcText->Str(), psDesc->dwMipMapCount);
    CStr cPart;
    if (psDesc->dwFlags & DDSD_PIXELFORMAT)
        pcText->Format("%s PixelFormat(%s)", pcText->Str(), DxFormatString(&cPart, &psDesc->ddpfPixelFormat));
    if (psDesc->dwFlags & DDSD_CAPS)
        pcText->Format("%s Caps(%s)", pcText->Str(), DxCapsString(&cPart, &psDesc->ddsCaps));
    if (psDesc->dwFlags & DDSD_CKDESTBLT)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKDESTBLT");
    if (psDesc->dwFlags & DDSD_CKDESTOVERLAY)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKDESTOVERLAY");
    if (psDesc->dwFlags & DDSD_CKSRCBLT)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKSRCBLT");
    if (psDesc->dwFlags & DDSD_CKSRCOVERLAY)
        pcText->Format("%s %s", pcText->Str(), "DDSD_CKSRCOVERLAY");
    return pcText->Str();
}

// FUNCTION: AOA_2_8_0 0x563910
// ?DxFormatString@@YAPBDPAVCStr@@PBU_DDPIXELFORMAT@@@Z
const char* DxFormatString(CStr* pcText, const DDPIXELFORMAT* psFormat)
{
    if (pcText->IsEmpty())
        pcText->Reserve(TEXT_ROOM);
    pcText->Empty();
    *pcText = "";
    if (psFormat->dwFlags & DDPF_ALPHAPIXELS)
        pcText->Format("%s %s(0x%x)", pcText->Str(), "AlphaMask", psFormat->dwRGBAlphaBitMask);
    if (psFormat->dwFlags & DDPF_COMPRESSED)
        pcText->Format("%s %s", pcText->Str(), "DDPF_COMPRESSED");
    if (psFormat->dwFlags & DDPF_FOURCC)
        pcText->Format("%s %s", pcText->Str(), "DDPF_FOURCC");
    if (psFormat->dwFlags & DDPF_PALETTEINDEXED1)
        pcText->Format("%s %s", pcText->Str(), "DDPF_PALETTEINDEXED1");
    if (psFormat->dwFlags & DDPF_PALETTEINDEXED2)
        pcText->Format("%s %s", pcText->Str(), "DDPF_PALETTEINDEXED2");
    if (psFormat->dwFlags & DDPF_PALETTEINDEXED4)
        pcText->Format("%s %s", pcText->Str(), "DDPF_PALETTEINDEXED4");
    if (psFormat->dwFlags & DDPF_PALETTEINDEXED8)
        pcText->Format("%s %s", pcText->Str(), "DDPF_PALETTEINDEXED8");
    if (psFormat->dwFlags & DDPF_PALETTEINDEXEDTO8)
        pcText->Format("%s %s", pcText->Str(), "DDPF_PALETTEINDEXEDTO8");
    if (psFormat->dwFlags & DDPF_RGBTOYUV)
        pcText->Format("%s %s", pcText->Str(), "DDPF_RGBTOYUV");
    if (psFormat->dwFlags & DDPF_ALPHA)
        pcText->Format("%s AlphaBitDepth(%d)", pcText->Str(), psFormat->dwAlphaBitDepth);
    if (psFormat->dwFlags & DDPF_RGB)
        pcText->Format("%s RGB(%d) Format(%d%d%d)", pcText->Str(), psFormat->dwRGBBitCount,
            CountBits(psFormat->dwRBitMask), CountBits(psFormat->dwGBitMask), CountBits(psFormat->dwBBitMask));
    if (psFormat->dwFlags & DDPF_YUV)
        pcText->Format("%s YUVBitCount(%d) YUVMask(%X, %X, %X)", pcText->Str(), psFormat->dwYUVBitCount,
            CountBits(psFormat->dwYBitMask), CountBits(psFormat->dwUBitMask), CountBits(psFormat->dwVBitMask));
    if (psFormat->dwFlags & DDPF_ZBUFFER)
        pcText->Format("%s ZBuffer(%d)", pcText->Str(), psFormat->dwZBufferBitDepth);
    return pcText->Str();
}

const char* DxCapsString(CStr* pcText, const DDSCAPS* psCaps)
{
    if (pcText->IsEmpty())
        pcText->Reserve(TEXT_ROOM);
    pcText->Empty();
    *pcText = "";
    if (psCaps->dwCaps & DDSCAPS_3DDEVICE)
        AddWord(pcText, "3DDEVICE");
    if (psCaps->dwCaps & DDSCAPS_ALLOCONLOAD)
        pcText->Format("%s %s", pcText->Str(), "ALLOCONLOAD");
    if (psCaps->dwCaps & DDSCAPS_ALPHA)
        pcText->Format("%s %s", pcText->Str(), "ALPHA");
    if (psCaps->dwCaps & DDSCAPS_BACKBUFFER)
        pcText->Format("%s %s", pcText->Str(), "BACKBUFFER");
    if (psCaps->dwCaps & DDSCAPS_COMPLEX)
        pcText->Format("%s %s", pcText->Str(), "COMPLEX");
    if (psCaps->dwCaps & DDSCAPS_FLIP)
        pcText->Format("%s %s", pcText->Str(), "FLIP");
    if (psCaps->dwCaps & DDSCAPS_FRONTBUFFER)
        pcText->Format("%s %s", pcText->Str(), "FRONTBUFFER");
    if (psCaps->dwCaps & DDSCAPS_HWCODEC)
        pcText->Format("%s %s", pcText->Str(), "HWCODEC");
    if (psCaps->dwCaps & DDSCAPS_LIVEVIDEO)
        pcText->Format("%s %s", pcText->Str(), "LIVEVIDEO");
    if (psCaps->dwCaps & DDSCAPS_MIPMAP)
        pcText->Format("%s %s", pcText->Str(), "MIPMAP");
    if (psCaps->dwCaps & DDSCAPS_MODEX)
        pcText->Format("%s %s", pcText->Str(), "MODEX");
    if (psCaps->dwCaps & DDSCAPS_OFFSCREENPLAIN)
        pcText->Format("%s %s", pcText->Str(), "OFFSCREENPLAIN");
    if (psCaps->dwCaps & DDSCAPS_OVERLAY)
        pcText->Format("%s %s", pcText->Str(), "OVERLAY");
    if (psCaps->dwCaps & DDSCAPS_OWNDC)
        pcText->Format("%s %s", pcText->Str(), "OWNDC");
    if (psCaps->dwCaps & DDSCAPS_PALETTE)
        pcText->Format("%s %s", pcText->Str(), "PALETTE");
    if (psCaps->dwCaps & DDSCAPS_PRIMARYSURFACE)
        pcText->Format("%s %s", pcText->Str(), "PRIMARYSURFACE");
    if (psCaps->dwCaps & DDSCAPS_SYSTEMMEMORY)
        pcText->Format("%s %s", pcText->Str(), "SYSTEMMEMORY");
    if (psCaps->dwCaps & DDSCAPS_TEXTURE)
        pcText->Format("%s %s", pcText->Str(), "TEXTURE");
    if (psCaps->dwCaps & DDSCAPS_VIDEOMEMORY)
        pcText->Format("%s %s", pcText->Str(), "VIDEOMEMORY");
    if (psCaps->dwCaps & DDSCAPS_VISIBLE)
        pcText->Format("%s %s", pcText->Str(), "VISIBLE");
    if (psCaps->dwCaps & DDSCAPS_WRITEONLY)
        pcText->Format("%s %s", pcText->Str(), "WRITEONLY");
    if (psCaps->dwCaps & DDSCAPS_ZBUFFER)
        pcText->Format("%s %s", pcText->Str(), "ZBUFFER");
    return pcText->Str();
}

// FUNCTION: AOA_2_8_0 0x563c10
// ?DxCapsString@@YAPBDPAVCStr@@PBU_DDSCAPS2@@@Z
const char* DxCapsString(CStr* pcText, const DDSCAPS2* psCaps)
{
    if (pcText->IsEmpty())
        pcText->Reserve(TEXT_ROOM);
    pcText->Empty();
    *pcText = "";
    if (psCaps->dwCaps & DDSCAPS_3DDEVICE)
        AddWord(pcText, "3DDEVICE");
    if (psCaps->dwCaps & DDSCAPS_ALLOCONLOAD)
        pcText->Format("%s %s", pcText->Str(), "ALLOCONLOAD");
    if (psCaps->dwCaps & DDSCAPS_ALPHA)
        pcText->Format("%s %s", pcText->Str(), "ALPHA");
    if (psCaps->dwCaps & DDSCAPS_BACKBUFFER)
        pcText->Format("%s %s", pcText->Str(), "BACKBUFFER");
    if (psCaps->dwCaps & DDSCAPS_COMPLEX)
        pcText->Format("%s %s", pcText->Str(), "COMPLEX");
    if (psCaps->dwCaps & DDSCAPS_FLIP)
        pcText->Format("%s %s", pcText->Str(), "FLIP");
    if (psCaps->dwCaps & DDSCAPS_FRONTBUFFER)
        pcText->Format("%s %s", pcText->Str(), "FRONTBUFFER");
    if (psCaps->dwCaps & DDSCAPS_HWCODEC)
        pcText->Format("%s %s", pcText->Str(), "HWCODEC");
    if (psCaps->dwCaps & DDSCAPS_LIVEVIDEO)
        pcText->Format("%s %s", pcText->Str(), "LIVEVIDEO");
    if (psCaps->dwCaps & DDSCAPS_MIPMAP)
        pcText->Format("%s %s", pcText->Str(), "MIPMAP");
    if (psCaps->dwCaps & DDSCAPS_MODEX)
        pcText->Format("%s %s", pcText->Str(), "MODEX");
    if (psCaps->dwCaps & DDSCAPS_OFFSCREENPLAIN)
        pcText->Format("%s %s", pcText->Str(), "OFFSCREENPLAIN");
    if (psCaps->dwCaps & DDSCAPS_OVERLAY)
        pcText->Format("%s %s", pcText->Str(), "OVERLAY");
    if (psCaps->dwCaps & DDSCAPS_OWNDC)
        pcText->Format("%s %s", pcText->Str(), "OWNDC");
    if (psCaps->dwCaps & DDSCAPS_PALETTE)
        pcText->Format("%s %s", pcText->Str(), "PALETTE");
    if (psCaps->dwCaps & DDSCAPS_PRIMARYSURFACE)
        pcText->Format("%s %s", pcText->Str(), "PRIMARYSURFACE");
    if (psCaps->dwCaps & DDSCAPS_SYSTEMMEMORY)
        pcText->Format("%s %s", pcText->Str(), "SYSTEMMEMORY");
    if (psCaps->dwCaps & DDSCAPS_TEXTURE)
        pcText->Format("%s %s", pcText->Str(), "TEXTURE");
    if (psCaps->dwCaps & DDSCAPS_VIDEOMEMORY)
        pcText->Format("%s %s", pcText->Str(), "VIDEOMEMORY");
    if (psCaps->dwCaps & DDSCAPS_VISIBLE)
        pcText->Format("%s %s", pcText->Str(), "VISIBLE");
    if (psCaps->dwCaps & DDSCAPS_WRITEONLY)
        pcText->Format("%s %s", pcText->Str(), "WRITEONLY");
    if (psCaps->dwCaps & DDSCAPS_ZBUFFER)
        pcText->Format("%s %s", pcText->Str(), "ZBUFFER");
    if (psCaps->dwCaps2 & DDSCAPS2_HARDWAREDEINTERLACE)
        *pcText += " HARDWAREDEINTERLACE";
    if (psCaps->dwCaps2 & DDSCAPS2_HINTDYNAMIC)
        *pcText += " HINTDYNAMIC";
    if (psCaps->dwCaps2 & DDSCAPS2_HINTSTATIC)
        *pcText += " HINTSTATIC";
    if (psCaps->dwCaps2 & DDSCAPS2_TEXTUREMANAGE)
        *pcText += " TEXTUREMANAGE";
    if (psCaps->dwCaps2 & DDSCAPS2_OPAQUE)
        *pcText += " OPAQUE";
    if (psCaps->dwCaps2 & DDSCAPS2_HINTANTIALIASING)
        *pcText += " HINTANTIALIASING";
    if (psCaps->dwCaps2 & DDSCAPS2_CUBEMAP)
        *pcText += " CUBEMAP";
    if (psCaps->dwCaps2 & DDSCAPS2_CUBEMAP_POSITIVEX)
        *pcText += " CUBEMAP_POSITIVEX";
    if (psCaps->dwCaps2 & DDSCAPS2_CUBEMAP_NEGATIVEX)
        *pcText += " CUBEMAP_NEGATIVEX";
    if (psCaps->dwCaps2 & DDSCAPS2_CUBEMAP_POSITIVEY)
        *pcText += " CUBEMAP_POSITIVEY";
    if (psCaps->dwCaps2 & DDSCAPS2_CUBEMAP_NEGATIVEY)
        *pcText += " CUBEMAP_NEGATIVEY";
    if (psCaps->dwCaps2 & DDSCAPS2_CUBEMAP_POSITIVEZ)
        *pcText += " CUBEMAP_POSITIVEZ";
    if (psCaps->dwCaps2 & DDSCAPS2_CUBEMAP_NEGATIVEZ)
        *pcText += " CUBEMAP_NEGATIVEZ";
    if (psCaps->dwCaps2 & DDSCAPS2_MIPMAPSUBLEVEL)
        *pcText += " MIPMAPSUBLEVEL";
    if (psCaps->dwCaps2 & DDSCAPS2_D3DTEXTUREMANAGE)
        *pcText += " D3DTEXTUREMANAGE";
    if (psCaps->dwCaps2 & DDSCAPS2_DONOTPERSIST)
        *pcText += " DONOTPERSIST";
    if (psCaps->dwCaps2 & DDSCAPS2_STEREOSURFACELEFT)
        *pcText += " STEREOSURFACELEFT";
    return pcText->Str();
}

// FUNCTION: AOA_2_8_0 0x564800
// ?DxErrorString@@YAPBDJ@Z
const char* DxErrorString(HRESULT hr)
{
    switch (hr)
    {
    case DDERR_UNSUPPORTED:
        return "DDERR_UNSUPPORTED";
    case DDERR_GENERIC:
        return "DDERR_GENERIC";
    case DDERR_NOTINITIALIZED:
        return "DDERR_NOTINITIALIZED";
    case DDERR_OUTOFMEMORY:
        return "DDERR_OUTOFMEMORY";
    case DDERR_INVALIDPARAMS:
        return "DDERR_INVALIDPARAMS";
    case DDERR_ALREADYINITIALIZED:
        return "DDERR_ALREADYINITIALIZED ";
    case DDERR_CANNOTATTACHSURFACE:
        return "DDERR_CANNOTATTACHSURFACE";
    case DDERR_CURRENTLYNOTAVAIL:
        return "DDERR_CURRENTLYNOTAVAIL";
    case DDERR_EXCEPTION:
        return "DDERR_EXCEPTION";
    case DDERR_INVALIDCAPS:
        return "DDERR_INVALIDCAPS";
    case DDERR_INVALIDMODE:
        return "DDERR_INVALIDMODE";
    case DDERR_HEIGHTALIGN:
        return "DDERR_HEIGHTALIGN";
    case DDERR_INCOMPATIBLEPRIMARY:
        return "DDERR_INCOMPATIBLEPRIMARY";
    case DDERR_INVALIDCLIPLIST:
        return "DDERR_INVALIDCLIPLIST";
    case DDERR_INVALIDOBJECT:
        return "DDERR_INVALIDOBJECT";
    case DDERR_INVALIDPIXELFORMAT:
        return "DDERR_INVALIDPIXELFORMAT";
    case DDERR_INVALIDRECT:
        return "DDERR_INVALIDRECT";
    case DDERR_NOGDI:
        return "DDERR_NOGDI";
    case DDERR_NOFLIPHW:
        return "DDERR_NOFLIPHW";
    case DDERR_NOEXCLUSIVEMODE:
        return "DDERR_NOEXCLUSIVEMODE";
    case DDERR_NODIRECTDRAWSUPPORT:
        return "DDERR_NODIRECTDRAWSUPPORT";
    case DDERR_LOCKEDSURFACES:
        return "DDERR_LOCKEDSURFACES";
    case DDERR_NO3D:
        return "DDERR_NO3D";
    case DDERR_NOALPHAHW:
        return "DDERR_NOALPHAHW";
    case DDERR_NOCLIPLIST:
        return "DDERR_NOCLIPLIST";
    case DDERR_NOCOLORCONVHW:
        return "DDERR_NOCOLORCONVHW";
    case DDERR_NOCOLORKEY:
        return "DDERR_NOCOLORKEY";
    case DDERR_NOCOLORKEYHW:
        return "DDERR_NOCOLORKEYHW";
    case DDERR_NOCOOPERATIVELEVELSET:
        return "DDERR_NOCOOPERATIVELEVELSET";
    case DDERR_NOMIRRORHW:
        return "DDERR_NOMIRRORHW";
    case DDERR_NOOVERLAYHW:
        return "DDERR_NOOVERLAYHW";
    case DDERR_NORASTEROPHW:
        return "DDERR_NORASTEROPHW";
    case DDERR_NOTFOUND:
        return "DDERR_NOTFOUND";
    case DDERR_NOROTATIONHW:
        return "DDERR_NOROTATIONHW";
    case DDERR_DIRECTDRAWALREADYCREATED:
        return "DDERR_DIRECTDRAWALREADYCREATED";
    case DDERR_WASSTILLDRAWING:
        return "DDERR_WASSTILLDRAWING";
    case DDERR_VERTICALBLANKINPROGRESS:
        return "DDERR_VERTICALBLANKINPROGRESS";
    case DDERR_SURFACEBUSY:
        return "DDERR_SURFACEBUSY";
    case DDERR_SURFACELOST:
        return "DDERR_SURFACELOST";
    case DDERR_SURFACENOTATTACHED:
        return "DDERR_SURFACENOTATTACHED";
    case DDERR_SURFACEALREADYATTACHED:
        return "DDERR_SURFACEALREADYATTACHED";
    case DDERR_OUTOFVIDEOMEMORY:
        return "DDERR_OUTOFVIDEOMEMORY";
    case DDERR_NODIRECTDRAWHW:
        return "DDERR_NODIRECTDRAWHW";
    case DDERR_CANTLOCKSURFACE:
        return "DDERR_CANTLOCKSURFACE";
    case DDERR_INVALIDDIRECTDRAWGUID:
        return "DDERR_INVALIDDIRECTDRAWGUID";
    case DDERR_COLORKEYNOTSET:
        return "DDERR_COLORKEYNOTSET";
    case DDERR_NOSTRETCHHW:
        return "DDERR_NOSTRETCHHW";
    case DDERR_NOT4BITCOLOR:
        return "DDERR_NOT4BITCOLOR";
    case DDERR_NOT4BITCOLORINDEX:
        return "DDERR_NOT4BITCOLORINDEX";
    case DDERR_NOT8BITCOLOR:
        return "DDERR_NOT8BITCOLOR";
    case DDERR_NOTEXTUREHW:
        return "DDERR_NOTEXTUREHW";
    case DDERR_NOVSYNCHW:
        return "DDERR_NOVSYNCHW";
    case DDERR_NOZBUFFERHW:
        return "DDERR_NOZBUFFERHW";
    case DDERR_NOZOVERLAYHW:
        return "DDERR_NOZOVERLAYHW";
    case DDERR_OUTOFCAPS:
        return "DDERR_OUTOFCAPS";
    case DDERR_OVERLAYCANTCLIP:
        return "DDERR_OVERLAYCANTCLIP";
    case DDERR_OVERLAYCOLORKEYONLYONEACTIVE:
        return "DDERR_OVERLAYCOLORKEYONLYONEACTIVE";
    case DDERR_PALETTEBUSY:
        return "DDERR_PALETTEBUSY";
    case DDERR_SURFACEALREADYDEPENDENT:
        return "DDERR_SURFACEALREADYDEPENDENT";
    case DDERR_SURFACEISOBSCURED:
        return "DDERR_SURFACEISOBSCURED";
    case DDERR_TOOBIGHEIGHT:
        return "DDERR_TOOBIGHEIGHT";
    case DDERR_TOOBIGSIZE:
        return "DDERR_TOOBIGSIZE";
    case DDERR_TOOBIGWIDTH:
        return "DDERR_TOOBIGWIDTH";
    case DDERR_UNSUPPORTEDFORMAT:
        return "DDERR_UNSUPPORTEDFORMAT";
    case DDERR_UNSUPPORTEDMASK:
        return "DDERR_UNSUPPORTEDMASK";
    case DDERR_XALIGN:
        return "DDERR_XALIGN";
    case DDERR_PRIMARYSURFACEALREADYEXISTS:
        return "DDERR_PRIMARYSURFACEALREADYEXISTS";
    case DDERR_BLTFASTCANTCLIP:
        return "DDERR_BLTFASTCANTCLIP";
    case DDERR_NOTFLIPPABLE:
        return "DDERR_NOTFLIPPABLE";
    case DDERR_NOHWND:
        return "DDERR_NOHWND";
    case DDERR_NOEMULATION:
        return "DDERR_NOEMULATION";
    case DDERR_NOTLOCKED:
        return "DDERR_NOTLOCKED";
    case DDERR_EXCLUSIVEMODEALREADYSET:
        return "DDERR_EXCLUSIVEMODEALREADYSET";
    case DDERR_CANTCREATEDC:
        return "DDERR_CANTCREATEDC";
    case DDERR_CANTDUPLICATE:
        return "DDERR_CANTDUPLICATE";
    case DDERR_CLIPPERISUSINGHWND:
        return "DDERR_CLIPPERISUSINGHWND";
    case DDERR_DCALREADYCREATED:
        return "DDERR_DCALREADYCREATED";
    case DDERR_HWNDALREADYSET:
        return "DDERR_HWNDALREADYSET";
    case DDERR_HWNDSUBCLASSED:
        return "DDERR_HWNDSUBCLASSED";
    case DDERR_IMPLICITLYCREATED:
        return "DDERR_IMPLICITLYCREATED";
    case DDERR_INVALIDPOSITION:
        return "DDERR_INVALIDPOSITION";
    case DDERR_INVALIDSURFACETYPE:
        return "DDERR_INVALIDSURFACETYPE";
    case DDERR_NOBLTHW:
        return "DDERR_NOBLTHW";
    case DDERR_NOCLIPPERATTACHED:
        return "DDERR_NOCLIPPERATTACHED";
    case DDERR_NODC:
        return "DDERR_NODC";
    case DDERR_NODDROPSHW:
        return "DDERR_NODDROPSHW";
    case DDERR_NOMIPMAPHW:
        return "DDERR_NOMIPMAPHW";
    case DDERR_NOOVERLAYDEST:
        return "DDERR_NOOVERLAYDEST";
    case DDERR_NOPALETTEATTACHED:
        return "DDERR_NOPALETTEATTACHED";
    case DDERR_NOPALETTEHW:
        return "DDERR_NOPALETTEHW";
    case DDERR_NOTAOVERLAYSURFACE:
        return "DDERR_NOTAOVERLAYSURFACE";
    case DDERR_NOTPALETTIZED:
        return "DDERR_NOTPALETTIZED";
    case DDERR_OVERLAYNOTVISIBLE:
        return "DDERR_OVERLAYNOTVISIBLE";
    case DDERR_REGIONTOOSMALL:
        return "DDERR_REGIONTOOSMALL";
    case DDERR_UNSUPPORTEDMODE:
        return "DDERR_UNSUPPORTEDMODE";
    case DDERR_WRONGMODE:
        return "DDERR_WRONGMODE";
    case DDERR_CANTPAGELOCK:
        return "DDERR_CANTPAGELOCK";
    case DDERR_NOTPAGELOCKED:
        return "DDERR_NOTPAGELOCKED";
    case DDERR_CANTPAGEUNLOCK:
        return "DDERR_CANTPAGEUNLOCK";
    case D3DERR_BADMINORVERSION:
        return "D3DERR_BADMINORVERSION";
    case D3DERR_EXECUTE_CREATE_FAILED:
        return "D3DERR_EXECUTE_CREATE_FAILED";
    case D3DERR_EXECUTE_DESTROY_FAILED:
        return "D3DERR_EXECUTE_DESTROY_FAILED";
    case D3DERR_EXECUTE_LOCK_FAILED:
        return "D3DERR_EXECUTE_LOCK_FAILED";
    case D3DERR_EXECUTE_UNLOCK_FAILED:
        return "D3DERR_EXECUTE_UNLOCK_FAILED";
    case D3DERR_EXECUTE_LOCKED:
        return "D3DERR_EXECUTE_LOCKED";
    case D3DERR_EXECUTE_NOT_LOCKED:
        return "D3DERR_EXECUTE_NOT_LOCKED";
    case D3DERR_EXECUTE_FAILED:
        return "D3DERR_EXECUTE_FAILED";
    case D3DERR_EXECUTE_CLIPPED_FAILED:
        return "D3DERR_CLIPPED_FAILED";
    case D3DERR_TEXTURE_NO_SUPPORT:
        return "D3DERR_TEXTURE_NO_SUPPORT";
    case D3DERR_TEXTURE_CREATE_FAILED:
        return "D3DERR_TEXTURE_CREATE_FAILED";
    case D3DERR_TEXTURE_DESTROY_FAILED:
        return "D3DERR_TEXTURE_DESTROY_FAILED";
    case D3DERR_TEXTURE_LOCK_FAILED:
        return "D3DERR_TEXTURE_LOCK_FAILED";
    case D3DERR_TEXTURE_UNLOCK_FAILED:
        return "D3DERR_TEXTURE_UNLOCK_FAILED";
    case D3DERR_TEXTURE_LOAD_FAILED:
        return "D3DERR_LOAD_FAILED";
    case D3DERR_TEXTURE_SWAP_FAILED:
        return "D3DERR_SWAP_FAILED";
    case D3DERR_TEXTURE_LOCKED:
        return "D3DERR_TEXTURE_LOCKED";
    case D3DERR_TEXTURE_NOT_LOCKED:
        return "D3DERR_TEXTURE_NOT_LOCKED";
    case D3DERR_TEXTURE_GETSURF_FAILED:
        return "D3DERR_TEXTURE_GETSURF_FAILED";
    case D3DERR_MATRIX_CREATE_FAILED:
        return "D3DERR_MATRIX_CREATE_FAILED";
    case D3DERR_MATRIX_DESTROY_FAILED:
        return "D3DERR_MATRIX_DESTROY_FAILED";
    case D3DERR_MATRIX_SETDATA_FAILED:
        return "D3DERR_MATRIX_SETDATA_FAILED";
    case D3DERR_MATRIX_GETDATA_FAILED:
        return "D3DERR_MAXTRIX_GETDATA_FAILED";
    case D3DERR_SETVIEWPORTDATA_FAILED:
        return "D3DERR_SETVIEWPORTDATA_FAILED";
    case D3DERR_MATERIAL_CREATE_FAILED:
        return "D3DERR_MATERIAL_CREATE_FAILED";
    case D3DERR_MATERIAL_DESTROY_FAILED:
        return "D3DERR_MATERIAL_DESTROY_FAILED";
    case D3DERR_MATERIAL_SETDATA_FAILED:
        return "D3DERR_MATERIAL_SETDATA_FAILED";
    case D3DERR_MATERIAL_GETDATA_FAILED:
        return "D3DERR_MATERIAL_GETDATA_FAILED";
    case D3DERR_LIGHT_SET_FAILED:
        return "D3DERR_LIGHT_SET_FAILED";
    case D3DERR_SCENE_NOT_IN_SCENE:
        return "D3DERR_SCENE_NOT_IN_SCENE";
    case D3DERR_SCENE_IN_SCENE:
        return "D3DERR_SCENE_IN_SCENE";
    case D3DERR_SCENE_BEGIN_FAILED:
        return "D3DERR_SCENE_BEGIN_FAILED";
    case DD_OK:
        return "DD_OK";
    case D3DERR_SCENE_END_FAILED:
        return "D3DERR_SCENE_END_FAILED";
    }
    return "DIRECT DRAW Unknown return code";
}

// emitted here from headers
// FUNCTION: AOA_2_8_0 0x4532d0
// ?UpdateLength@CStr@@QAEXXZ
