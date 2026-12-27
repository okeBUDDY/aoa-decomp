// windows.h with a POINT and a SIZE that have constructors, for the files that
// do without MFC. The exe shows which they are: the copies of the headers'
// inline functions stand too early in their code for the long headers of MFC to
// have come first. The names of this file and of its classes are guesses; in
// files with MFC the classes are MFC's own.
#ifndef WINTYPES_HPP
#define WINTYPES_HPP

#ifndef __AFXWIN_H__
#include <windows.h>

class CSize : public tagSIZE {
 public:
  CSize() {}
  CSize(int iWidth, int iHeight) {
    cx = iWidth;
    cy = iHeight;
  }
};

class CPoint : public tagPOINT {
 public:
  CPoint() {}
  CPoint(int iX, int iY) {
    x = iX;
    y = iY;
  }
  CPoint(POINT pt) { *(POINT*)this = pt; }
  void Offset(int iX, int iY) {
    x += iX;
    y += iY;
  }
};
#endif

#endif
