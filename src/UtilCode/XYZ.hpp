// Three-float vector (the original's CXYZ_f, named in DataStream.hpp's assert
// text). Only the layout is known.
#ifndef XYZ_HPP
#define XYZ_HPP

struct CXYZ_f
{
    float x, y, z;

    void Set(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
};

// A colour in floats (named in the same assert text).
struct CRGB_f
{
    float r, g, b;
};

#endif
