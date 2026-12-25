// A picture the image manager has read (from DxImageMgr.cpp's asserts:
// psInfo->cTgaInfo). Placeholder names apart from that.
#ifndef DXIMAGEINFO_HPP
#define DXIMAGEINFO_HPP

#include "../GfxCode/TgaReader.hpp"

struct SDxImageInfo                              // 0x28 bytes
{
    SDxImageInfo() { m_pcPixels = NULL; }
    ~SDxImageInfo() { Free(); }
    void Free()
    {
        if (m_pcPixels)
        {
            delete m_pcPixels;
            m_pcPixels = NULL;
        }
        cTgaInfo.Reset();
    }
    const char* GetPixels() const { return m_pcPixels; }

    CTgaInfo cTgaInfo;                   // +0x00
    char*    m_pcPixels;                 // +0x24
};

#endif
