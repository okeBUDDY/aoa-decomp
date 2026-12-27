// Turns points in the world into points on the screen (original:
// D:\dv\aoa\src\AoAClientCode\PointProjection.cpp, 0x47C2F0-0x47C4BF).
// The original's names here: m_psK.
#ifndef POINTPROJECTION_HPP
#define POINTPROJECTION_HPP

struct SShipState;  // AoAGame.h
class CVector;

class CPointProjection  // 0x18 bytes
{
 public:
  CPointProjection();                                       // 0x47C2F0
  void SetSize(unsigned int uWidth, unsigned int uHeight);  // 0x47C310
  // each point becomes its place on the screen, and its distance along the view
  void Project(CVector* pvPoints, unsigned int uCount,
               bool bPerspective);  // 0x47C330
  void SetViewDist(float fDist) { m_fViewDist = fDist; }
  void SetViewer(SShipState* psState) { m_psK = psState; }

  float m_fViewDist;       // +0x00
  unsigned int m_uWidth;   // +0x04
  unsigned int m_uHeight;  // +0x08
  int m_iCenterX;          // +0x0C
  int m_iCenterY;          // +0x10
  SShipState* m_psK;       // +0x14 where the viewer is
};

#endif
