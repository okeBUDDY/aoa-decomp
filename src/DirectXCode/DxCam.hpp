// The cameras of the 3D scene. Only the list of them is made and handed to the
// objects; no camera is ever made in what is left. Placeholder names.
#ifndef DXCAM_HPP
#define DXCAM_HPP

#include "../UtilCode/LinkList.hpp"

class CDxCam
{
public:
    virtual ~CDxCam() {}
};

class CDxCamMgr
{
public:
    CDxCamMgr();                                    // 0x448b90 (folded)
    ~CDxCamMgr();                                   // 0x535640 (folded)

    CLinkIDList<CDxCam, unsigned int> m_cCams;      // +0x00
};

#endif
