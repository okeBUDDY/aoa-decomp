// The vector class of the 3D code. AoA_Scene.cpp had it long before the matrices,
// so it had a header of its own (file and class names are guesses).
#ifndef GFXVECTOR_HPP
#define GFXVECTOR_HPP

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

#endif
