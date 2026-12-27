// Three-float vector (the original's CXYZ_f, named in DataStream.hpp's assert
// text). Only the layout is known.
#ifndef XYZ_HPP
#define XYZ_HPP

struct CXYZ_f {
  float x, y, z;

  void Set(float fX, float fY, float fZ) {
    x = fX;
    y = fY;
    z = fZ;
  }
};

// Two floats that are read from a file together. Placeholder name.
struct SFloatPair {
  void Set(float fX, float fY) {
    x = fX;
    y = fY;
  }
  float x, y;
};

// A colour in floats (named in the same assert text).
struct CRGB_f {
  float r, g, b;
};

// A matrix as it is read from a file and written. Placeholder name.
struct CMatrix_f {
  float m[4][4];
};

#endif
