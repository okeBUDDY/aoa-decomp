// Frames, matrices and vectors for the 3D code (0x50ac70-0x50b7af; the
// original's file and class names are unknown).
#ifndef GFXMATRIX_HPP
#define GFXMATRIX_HPP

#define MIN_VECTOR_LEN 0.001f

inline float Sqr(float f) { return f * f; }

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
    CVector(const CVector& rvVec) : D3DVECTOR(rvVec) {}
    void SetAll(float f) { Set(f, f, f); }
    void Clear() { Set(0, 0, 0); }
    friend CVector operator*(const CVector& rvVec, float fScale)
    {
        return CVector(rvVec.x * fScale, rvVec.y * fScale, rvVec.z * fScale);
    }
    friend CVector operator*(float fScale, const CVector& rvVec)       // 0x41de50
    {
        return CVector(rvVec.x * fScale, rvVec.y * fScale, rvVec.z * fScale);
    }
    friend CVector operator+(const CVector& rvA, const CVector& rvB)   // 0x44d350
    {
        return CVector(rvA.x + rvB.x, rvA.y + rvB.y, rvA.z + rvB.z);
    }
    friend CVector operator-(const CVector& rvVec) { return CVector(-rvVec.x, -rvVec.y, -rvVec.z); }
    friend CVector operator-(const CVector& rvA, const CVector& rvB)   // 0x44d380
    {
        return CVector(rvA.x - rvB.x, rvA.y - rvB.y, rvA.z - rvB.z);
    }
    CVector& operator+=(const CVector& rvVec)    // 0x44d3e0
    {
        x = rvVec.x + x;
        y = rvVec.y + y;
        z = rvVec.z + z;
        return *this;
    }
    CVector& operator*=(float fScale)
    {
        x *= fScale;
        y *= fScale;
        z *= fScale;
        return *this;
    }
    CVector& operator/=(float fScale)
    {
        x /= fScale;
        y /= fScale;
        z /= fScale;
        return *this;
    }
    CVector& operator-=(const CVector& rvVec)
    {
        x = (float)(x - rvVec.x);
        y = (float)(y - rvVec.y);
        z = (float)(z - rvVec.z);
        return *this;
    }
    CVector& operator*=(const CVector& rvVec)
    {
        x = rvVec.x * x;
        y = rvVec.y * y;
        z = rvVec.z * z;
        return *this;
    }
    float GetLength() const { return (float)sqrt((float)(x * x) + (float)(y * y) + (float)(z * z)); }
    float GetLengthSq() const { return x * x + y * y + z * z; }    // 0x41ded0
    // the same as GetLength, by way of GetLengthSq
    float GetLen() const { return (float)sqrt(GetLengthSq()); }
    // and by way of both sqrtf and GetLengthSq
    float GetLenRoot() const { return sqrtf(GetLengthSq()); }
    // and by way of Dot
    float GetLenDot() const { return sqrtf(Dot(*this)); }
    // makes the vector one long, by way of GetLengthSq
    void NormalizeLen()
    {
        float fLen = sqrtf(GetLengthSq());
        x /= fLen;
        y /= fLen;
        z /= fLen;
    }
    void DivideBy(float fScale)
    {
        x /= fScale;
        y /= fScale;
        z /= fScale;
    }
    // the cross product, kept in this vector
    CVector& CrossWith(const CVector& rvVec)
    {
        float fX = x;
        float fY = y;
        x = fY * rvVec.z - rvVec.y * z;
        y = rvVec.x * z - rvVec.z * fX;
        z = rvVec.y * fX - rvVec.x * fY;
        return *this;
    }
    // rvA - rvB (0x5009d0)
    void SetDiff(const CVector& rvA, const CVector& rvB)
    {
        x = rvA.x - rvB.x;
        y = rvA.y - rvB.y;
        z = rvA.z - rvB.z;
    }
    float Dot(float fX, float fY, float fZ) const { return x * fX + y * fY + z * fZ; }
    float Dot(const CVector& rvVec) const { return (y * rvVec.y + z * rvVec.z) + x * rvVec.x; }
    float GetDistance(const CVector& rvVec) const   // 0x4e9f70
    {
        float fX = x - rvVec.x;
        float fY = y - rvVec.y;
        float fZ = z - rvVec.z;
        return (float)sqrt(fX * fX + fY * fY + fZ * fZ);
    }
    float GetDistanceSq(const CVector& rvVec) const
    {
        float fX = x - rvVec.x;
        float fY = y - rvVec.y;
        float fZ = z - rvVec.z;
        return fX * fX + fY * fY + fZ * fZ;
    }
    friend float Distance(const CVector& rvA, const CVector& rvB) { return rvA.GetDistance(rvB); }
    // makes the vector one long and returns its old length
    float Normalize()                        // 0x44dda0
    {
        float fLen = sqrtf(x * x + y * y + z * z);
        x /= fLen;
        y /= fLen;
        z /= fLen;
        return fLen;
    }
    // the same, but leaves a vector of no length alone (placeholder name)
    float NormalizeNonZero()
    {
        float fLen = GetLenDot();
        if (fLen > 0.0f)
        {
            x /= fLen;
            y /= fLen;
            z /= fLen;
        }
        return fLen;
    }
    // the same, but leaves a vector that is too short alone (placeholder
    // name); the length has to be a double
    float NormalizeSafe()
    {
        double dLen = GetLength();
        float fLen = (float)dLen;
        if (fLen >= MIN_VECTOR_LEN)
        {
            x = (float)(x / dLen);
            y = (float)(y / dLen);
            z = (float)(z / dLen);
        }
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
    // rotates a vector into this frame
    void Transform(D3DVECTOR* pvVec)    // 0x53d690
    {
        float fZ = (m_vDir.z * pvVec->z + m_vUp.z * pvVec->y) + m_vRight.z * pvVec->x;
        float fY = (m_vDir.y * pvVec->z + m_vUp.y * pvVec->y) + m_vRight.y * pvVec->x;
        float fX = (m_vDir.x * pvVec->z + m_vUp.x * pvVec->y) + m_vRight.x * pvVec->x;
        pvVec->x = fX;
        pvVec->y = fY;
        pvVec->z = fZ;
    }
    // the other way: turns a vector into the frame's own axes, and with bMove
    // adds the position
    void TransformBack(D3DVECTOR* pvVec, bool bMove);   // 0x4f99e0
    // the same without the position
    void TransformBack(CVector* pvVec)
    {
        float fZ = (m_vDir.x * pvVec->x + m_vDir.y * pvVec->y) + m_vDir.z * pvVec->z;
        float fY = (m_vUp.x * pvVec->x + m_vUp.y * pvVec->y) + m_vUp.z * pvVec->z;
        pvVec->x = (m_vRight.y * pvVec->y + m_vRight.z * pvVec->z) + m_vRight.x * pvVec->x;
        pvVec->y = fY;
        pvVec->z = fZ;
    }
    // and moves it to the frame's position
    void MoveTo(CVector* pvVec, float fX, float fY, float fZ) const
    {
        pvVec->x = fX + m_vPos.x;
        pvVec->y = fY + m_vPos.y;
        pvVec->z = fZ + m_vPos.z;
    }
    void TransformPos(CVector* pvVec)
    {
        MoveTo(pvVec, m_vRight.x * pvVec->x + m_vUp.x * pvVec->y + m_vDir.x * pvVec->z,
            m_vRight.y * pvVec->x + m_vUp.y * pvVec->y + m_vDir.y * pvVec->z,
            m_vRight.z * pvVec->x + m_vUp.z * pvVec->y + m_vDir.z * pvVec->z);
    }
    void TurnAxis(D3DVECTOR& rvAxis);   // the same for one axis of a matrix, inline in GfxMatrix.cpp (placeholder name)
    // the same as Transform and TransformPos, for a copy of the vector (placeholder names)
    void TurnVec(CVector* pvVec) const
    {
        float fZ = m_vDir.z * pvVec->z;
        fZ += m_vRight.z * pvVec->x;
        fZ += m_vUp.z * pvVec->y;
        pvVec->Set((m_vRight.x * pvVec->x + m_vUp.x * pvVec->y) + m_vDir.x * pvVec->z,
            (m_vRight.y * pvVec->x + m_vUp.y * pvVec->y) + m_vDir.y * pvVec->z, fZ);
    }
    void TurnAndMove(CVector* pvVec) const
    {
        float fZ = m_vUp.z * pvVec->y;
        fZ += m_vDir.z * pvVec->z;
        fZ += m_vRight.z * pvVec->x;
        float fY = m_vDir.y * pvVec->z;
        fY += m_vRight.y * pvVec->x;
        fY += m_vUp.y * pvVec->y;
        float fX = m_vUp.x * pvVec->y;
        fX += m_vRight.x * pvVec->x;
        fX += m_vDir.x * pvVec->z;
        pvVec->x = fX + m_vPos.x;
        pvVec->y = fY + m_vPos.y;
        pvVec->z = fZ + m_vPos.z;
    }
    // and both for a list of vectors
    void TransformAll(CVector* pvVecs, unsigned int uNum)
    {
        for (unsigned int i = 0; i < uNum; i++)
        {
            CVector& rvVec = pvVecs[i];
            float fZ = (m_vRight.z * rvVec.x) + (m_vUp.z * rvVec.y) + (m_vDir.z * rvVec.z);
            float fY = (m_vRight.y * rvVec.x) + (m_vUp.y * rvVec.y) + (m_vDir.y * rvVec.z);
            rvVec.x = (m_vRight.x * rvVec.x) + (m_vUp.x * rvVec.y) + (m_vDir.x * rvVec.z);
            rvVec.y = fY;
            rvVec.z = fZ;
        }
    }
    void TransformBackAll(CVector* pvVecs, unsigned char ucNum)
    {
        for (unsigned int i = 0; i < ucNum; i++)
        {
            CVector& rvVec = pvVecs[i];
            float fZ = (m_vDir.x * rvVec.x) + (m_vDir.y * rvVec.y) + (m_vDir.z * rvVec.z);
            float fY = (m_vUp.x * rvVec.x) + (m_vUp.y * rvVec.y) + (m_vUp.z * rvVec.z);
            rvVec.x = (m_vRight.x * rvVec.x) + (m_vRight.y * rvVec.y) + (m_vRight.z * rvVec.z);
            rvVec.y = fY;
            rvVec.z = fZ;
        }
    }
    // the same as Transform, written another way
    void Rotate(CVector* pvVec) const
    {
        float fZ = (m_vDir.z * pvVec->z) + (m_vUp.z * pvVec->y) + (m_vRight.z * pvVec->x);
        float fY = (m_vDir.y * pvVec->z) + (m_vRight.y * pvVec->x) + (pvVec->y * m_vUp.y);
        pvVec->x = (m_vRight.x * pvVec->x) + (pvVec->z * m_vDir.x) + (pvVec->y * m_vUp.x);
        pvVec->y = fY;
        pvVec->z = fZ;
    }
    void RotateAll(CVector* pvVecs, unsigned int uNum) const
    {
        for (unsigned int i = 0; i < uNum; i++)
            Rotate(&pvVecs[i]);
    }
    void GetPos(D3DVECTOR* pvPos) const;    // 0x4fa3d0
    void SetAxes3(const D3DVECTOR& r, const D3DVECTOR& u, const D3DVECTOR& d)
    {
        m_vRight.x = r.x;
        m_vRight.y = r.y;
        m_vRight.z = r.z;
        m_vUp.x = u.x;
        m_vUp.y = u.y;
        m_vUp.z = u.z;
        m_vDir.x = d.x;
        m_vDir.y = d.y;
        m_vDir.z = d.z;
    }

    D3DVECTOR m_vRight;                 // +0x00
    float     m_fPad0c;
    D3DVECTOR m_vUp;                    // +0x10
    float     m_fPad1c;
    D3DVECTOR m_vDir;                   // +0x20
    float     m_fPad2c;
    D3DVECTOR m_vPos;                   // +0x30
};

inline void CFrame::TransformBack(D3DVECTOR* pvVec, bool bMove)
{
    float fZ = (m_vDir.x * pvVec->x) + (m_vDir.y * pvVec->y) + (m_vDir.z * pvVec->z);
    float fY = (m_vUp.x * pvVec->x) + (m_vUp.y * pvVec->y) + (m_vUp.z * pvVec->z);
    pvVec->x = (m_vRight.x * pvVec->x) + (m_vRight.y * pvVec->y) + (m_vRight.z * pvVec->z);
    pvVec->y = fY;
    pvVec->z = fZ;
    if (bMove)
    {
        pvVec->x += m_vPos.x;
        pvVec->y += m_vPos.y;
        pvVec->z += m_vPos.z;
    }
}

inline void CFrame::GetPos(D3DVECTOR* pvPos) const
{
    pvPos->x = m_vPos.x;
    pvPos->y = m_vPos.y;
    pvPos->z = m_vPos.z;
}

inline void CFrame::TurnAxis(D3DVECTOR& rvAxis)
{
    float fZ = (m_vDir.z * rvAxis.z) + (rvAxis.x * m_vRight.z) + (rvAxis.y * m_vUp.z);
    float fY = (m_vDir.y * rvAxis.z) + (rvAxis.x * m_vRight.y) + (rvAxis.y * m_vUp.y);
    rvAxis.x = (m_vDir.x * rvAxis.z) + (rvAxis.x * m_vRight.x) + (rvAxis.y * m_vUp.x);
    rvAxis.y = fY;
    rvAxis.z = fZ;
}

// Angles are looked up in sine and cosine tables, 9000 steps to pi.
#define MATRIX_PI          3.14159265f
#define MATRIX_ANGLES      18000

// A frame as a 4x4 transform, and the operations on it (placeholder name).
class CMatrix : public CFrame
{
public:
    CMatrix(bool bIdentity = true);            // 0x50af10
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
    void SetAxes(const D3DVECTOR& rvDir, const D3DVECTOR& rvRight, const D3DVECTOR& rvUp, const D3DVECTOR* pvPos)  // 0x41df90
    {
        m_vRight.x = rvRight.x;
        m_vRight.y = rvRight.y;
        m_vRight.z = rvRight.z;
        m_vUp.x = rvUp.x;
        m_vUp.y = rvUp.y;
        m_vUp.z = rvUp.z;
        m_vDir.x = rvDir.x;
        m_vDir.y = rvDir.y;
        m_vDir.z = rvDir.z;
        if (pvPos)
        {
            m_vPos.x = pvPos->x;
            m_vPos.y = pvPos->y;
            m_vPos.z = pvPos->z;
        }
    }
    // turns the axes into pcFrame; Turn is the same expanded inline
    CMatrix& SetFrame(CFrame* pcFrame)     // 0x450cc0
    {
        pcFrame->TurnAxis(m_vRight);
        pcFrame->TurnAxis(m_vUp);
        pcFrame->TurnAxis(m_vDir);
        return *this;
    }
    void Turn(CFrame* pcFrame)
    {
        pcFrame->Transform(&m_vRight);
        pcFrame->Transform(&m_vUp);
        pcFrame->Transform(&m_vDir);
    }
    void SetPos(const D3DVECTOR* pvPos)   // 0x450ca0
    {
        m_vPos.x = pvPos->x;
        m_vPos.y = pvPos->y;
        m_vPos.z = pvPos->z;
    }
    void PutPos(const D3DVECTOR& rvPos)    // the same, expanded inline
    {
        m_vPos.x = rvPos.x;
        m_vPos.y = rvPos.y;
        m_vPos.z = rvPos.z;
    }
    void PlaceAt(float fX, float fY, float fZ)      // the same through a vector
    {
        CVector vPos(fX, fY, fZ);
        m_vPos.x = vPos.x;
        m_vPos.y = vPos.y;
        m_vPos.z = vPos.z;
    }
    void PutPos(float fX, float fY, float fZ)
    {
        m_vPos.x = fX;
        m_vPos.y = fY;
        m_vPos.z = fZ;
    }

    float     m_fPad3c;                 // +0x3c

    static float s_afSin[MATRIX_ANGLES];   // 0x5e4524
    static float s_afCos[MATRIX_ANGLES];   // 0x5f5e64
    static bool  s_bTables;                // 0x6077a4 the tables are filled in
};

// How near and how far something can be from a point.
struct SDistRange
{
    void Set(float fMin, float fMax)
    {
        m_fMin = fMin;
        m_fMax = fMax;
    }

    float m_fMin;
    float m_fMax;
};

// The frame a model carries. It can spin about its axes, speeding up or
// slowing down about the first, and orbit a point (0x84 bytes).
// VTABLE: AOA_2_8_0 0x59edc0
class CModelFrame : public CMatrix
{
public:
    CModelFrame();                             // 0x50ac70
    virtual void Update(DWORD dwNow);          // 0x50ad30, slot 0
    CMatrix* GetMatrix() { return (CMatrix*)this; }
    void CopyAxes(const CFrame& rcFrame);      // 0x50acc0
    // the frame and how it moves; the speeding up is not copied
    CModelFrame& operator=(const CModelFrame& rcOther)
    {
        *(CMatrix*)this = rcOther;
        m_vCenter = rcOther.m_vCenter;
        m_vSpeed.x = rcOther.m_vSpeed.x;
        m_vSpeed.y = rcOther.m_vSpeed.y;
        m_vSpeed.z = rcOther.m_vSpeed.z;
        m_fDistSpeed = rcOther.m_fDistSpeed;
        m_sRange = rcOther.m_sRange;
        m_dwTime = rcOther.m_dwTime;
        m_bOrbit = rcOther.m_bOrbit;
        m_fDist = rcOther.m_fDist;
        return *this;
    }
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
    SDistRange m_sRange;                // +0x70
    DWORD     m_dwTime;                 // +0x78 of the last Update
    bool      m_bOrbit;                 // +0x7c
    float     m_fDist;                  // +0x80 from m_vCenter
};

#endif
