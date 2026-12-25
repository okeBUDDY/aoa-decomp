// Helpers for the POINT and SIZE of windows.h, which Rect.hpp does without.
#ifndef POINT_HPP
#define POINT_HPP

#include <windows.h>
#include "Rect.hpp"

// Set both members of a POINT or SIZE.
inline void SetPoint(POINT& rpt, int iX, int iY)
{
    rpt.x = iX;
    rpt.y = iY;
}
inline void SetExtent(SIZE& rs, int iWidth, int iHeight)
{
    rs.cx = iWidth;
    rs.cy = iHeight;
}

inline bool SRect::Contains(const POINT& rpt) const
{
    return rpt.x >= left && rpt.x <= right && rpt.y >= top && rpt.y <= bottom;
}

#endif
