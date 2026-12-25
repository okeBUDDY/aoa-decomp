// Inclusive screen rectangle (the original's SRect, named in DataStream.hpp's
// assert text). Method names are placeholders. Out-of-line copies: operator=
// 0x410320, Offset 0x4131d0, SetSize 0x512270.
#ifndef RECT_HPP
#define RECT_HPP

struct SRect
{
    int left, top, right, bottom;

    SRect() {}
    SRect(int iLeft, int iTop, int iRight, int iBottom) { Set(iLeft, iTop, iRight, iBottom); }

    SRect& operator=(const SRect& rs)
    {
        left = rs.left;
        top = rs.top;
        right = rs.right;
        bottom = rs.bottom;
        return *this;
    }
    void Set(int iLeft, int iTop, int iRight, int iBottom)
    {
        left = iLeft;
        top = iTop;
        bottom = iBottom;
        right = iRight;
    }
    // the same with the fields stored in order
    void SetAll(int iLeft, int iTop, int iRight, int iBottom)
    {
        left = iLeft;
        top = iTop;
        right = iRight;
        bottom = iBottom;
    }
    void SetTopLeft(int iX, int iY)
    {
        left = iX;
        top = iY;
    }
    void SetWidth(int iWidth) { right = left + iWidth - 1; }
    void SetHeight(int iHeight) { bottom = top + iHeight - 1; }
    int GetTop() const { return top; }
    int GetWidth() const { return right - left + 1; }
    int GetHeight() const { return bottom - top + 1; }
    bool IsNull() const { return (left | top | right | bottom) == 0; }
    // false while all four are 0 (placeholder name)
    bool IsSet() const { return (bottom | right | top | left) != 0; }
    int GetRange() const { return right - left; }
    void SetSize(int iWidth, int iHeight)
    {
        right = left + iWidth - 1;
        bottom = top + iHeight - 1;
    }
    void SetOrigin(int iX, int iY)
    {
        left = iX;
        top = iY;
    }
    SRect& Offset(int iX, int iY)
    {
        left += iX;
        right += iX;
        top += iY;
        bottom += iY;
        return *this;
    }
    // grows by iX and iY at each side
    void Inflate(int iX, int iY)
    {
        left -= iX;
        right += iX;
        top -= iY;
        bottom += iY;
    }
    void SetPos(int iX, int iY)
    {
        iX -= left;
        iY -= top;
        Offset(iX, iY);
    }
    void SetPosSize(int iX, int iY, int iWidth, int iHeight)
    {
        left = iX;
        right = iX + iWidth - 1;
        top = iY;
        bottom = iY + iHeight - 1;
    }
    // the same with the fields stored in order
    void SetArea(int iX, int iY, int iWidth, int iHeight)
    {
        left = iX;
        top = iY;
        right = iX + iWidth - 1;
        bottom = iY + iHeight - 1;
    }
    // 0x4eebd0 (GfxWinBase.cpp)
    bool Contains(int iX, int iY) const;
    bool Contains(const struct tagPOINT& rpt) const;     // Point.hpp
};

#endif
