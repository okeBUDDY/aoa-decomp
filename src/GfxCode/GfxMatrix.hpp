// Frames, matrices and vectors for the 3D code (0x50ac70-0x50b7af; the
// original's file and class names are unknown).
#ifndef GFXMATRIX_HPP
#define GFXMATRIX_HPP

// A vector with helpers (placeholder name).
class CVector : public D3DVECTOR
{
public:
    CVector() {}
    CVector(float fX, float fY, float fZ) { Set(fX, fY, fZ); }
    CVector(const D3DVECTOR& rvVec);         // 0x43faa0
    void Set(float fX, float fY, float fZ)   // 0x43e660
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    friend CVector operator*(const CVector& rvVec, float fScale)
    {
        return CVector(rvVec.x * fScale, rvVec.y * fScale, rvVec.z * fScale);
    }
    friend CVector operator+(const CVector& rvA, const CVector& rvB)   // 0x44d350
    {
        return CVector(rvA.x + rvB.x, rvA.y + rvB.y, rvA.z + rvB.z);
    }
    // makes the vector one long and returns its old length
    float Normalize()                        // 0x44dda0
    {
        float fLen = sqrtf(x * x + y * y + z * z);
        x /= fLen;
        y /= fLen;
        z /= fLen;
        return fLen;
    }
    void Cross(const D3DVECTOR& rvA, const D3DVECTOR& rvB)   // 0x50b3d0
    {
        x = rvA.y * rvB.z - rvA.z * rvB.y;
        y = rvA.z * rvB.x - rvA.x * rvB.z;
        z = rvA.x * rvB.y - rvA.y * rvB.x;
    }
};

// A frame: three axes and a position (placeholder name).
class CFrame
{
public:
    void Transform(D3DVECTOR* pvVec);   // 0x53d690 rotates a vector into this frame

    D3DVECTOR m_vRight;                 // +0x00
    float     m_fPad0c;
    D3DVECTOR m_vUp;                    // +0x10
    float     m_fPad1c;
    D3DVECTOR m_vDir;                   // +0x20
    float     m_fPad2c;
    D3DVECTOR m_vPos;                   // +0x30
};

// Angles are looked up in sine and cosine tables, 9000 steps to pi.
#define MATRIX_PI          3.14159265f
#define MATRIX_ANGLES      18000

// A frame as a 4x4 transform, and the operations on it (placeholder name).
class CMatrix : public CFrame
{
public:
    CMatrix(bool bIdentity);            // 0x50af10
    void SetIdentity();                 // 0x50af50
    void InitTables();                  // 0x50af70
    // multiplies the matrix at pcMatrix by this one
    void Apply(CMatrix* pcMatrix);      // 0x50b070
    void SetQuaternion(float fW, float fX, float fY, float fZ);   // 0x50b100
    // turn about the frame's own axes, in radians
    void RotateRight(float fAngle);     // 0x50b200
    void RotateUp(float fAngle);        // 0x50b410
    void RotateDir(float fAngle);       // 0x50b5e0
    // the axes, and the position unless pvPos is NULL
    void SetAxes(const D3DVECTOR& rvDir, const D3DVECTOR& rvRight, const D3DVECTOR& rvUp, const D3DVECTOR* pvPos);  // 0x41df90
    void SetFrame(CFrame* pcFrame);     // 0x450cc0 turns the axes into pcFrame
    void SetPos(const D3DVECTOR* pvPos);   // 0x450ca0

    float     m_fPad3c;                 // +0x3c

    static float s_afSin[MATRIX_ANGLES];   // 0x5e4524
    static float s_afCos[MATRIX_ANGLES];   // 0x5f5e64
    static bool  s_bTables;                // 0x6077a4 the tables are filled in
};

// The frame a model carries. It can spin about its axes, speeding up or
// slowing down about the first, and orbit a point (0x84 bytes).
class CModelFrame : public CMatrix
{
public:
    CModelFrame();                             // 0x50ac70
    virtual void Update(DWORD dwNow);          // 0x50ad30, slot 0
    void CopyAxes(const CFrame& rcFrame);      // 0x50acc0
    // turn about the right axis at fSpeed; with bAccel the speed changes by
    // fAccel per second until the frame has turned by fTarget
    void SetSpin(float fSpeed, float fAccel, bool bAccel, float fTarget);   // 0x50ad00

    D3DVECTOR m_vCenter;                // +0x44 point to orbit
    D3DVECTOR m_vSpeed;                 // +0x50 radians a second about each axis
    float     m_fAccel;                 // +0x5c
    float     m_fTarget;                // +0x60
    float     m_fTurned;                // +0x64
    bool      m_bAccel;                 // +0x68
    float     m_fDistSpeed;             // +0x6c
    float     m_fMinDist;               // +0x70
    float     m_fMaxDist;               // +0x74
    DWORD     m_dwTime;                 // +0x78 of the last Update
    bool      m_bOrbit;                 // +0x7c
    float     m_fDist;                  // +0x80 from m_vCenter
};

#endif
