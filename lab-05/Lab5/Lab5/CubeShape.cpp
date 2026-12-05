#include "CubeShape.h"
#include <algorithm>
#include <cstdlib>

void CubeShape::Show(HDC hdc, bool outline) {
    const long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    const long l = (std::min)(x1, x2), t = (std::min)(y1, y2);
    const long r = (std::max)(x1, x2), b = (std::max)(y1, y2);
    // Дві квадратні грані однакового розміру та чотири паралельні ребра.
    const long span = (std::min)(r - l, b - t);
    const long d = span / 3, side = span - d;
    Set(l, t + d, l + side, t + d + side);
    RectShape::Show(hdc, outline);
    Set(l + d, t, l + d + side, t + side);
    RectShape::Show(hdc, outline);
    const long xx[] = {l, l + side, l, l + side};
    const long yy[] = {t + d, t + d, t + d + side, t + d + side};
    for (int i = 0; i < 4; ++i) {
        Set(xx[i], yy[i], xx[i] + d, yy[i] - d);
        LineShape::Show(hdc, outline);
    }
    Set(x1, y1, x2, y2);
}

Shape* CubeShape::Clone() const {
    return new CubeShape(*this);
}

const wchar_t* CubeShape::GetName() const {
    return L"Каркас куба";
}

void CubeShape::SetDrag(long x1, long y1, long x2, long y2) {
    const long span = (std::min)(std::labs(x2-x1), std::labs(y2-y1));
    const long x = x1 + (x2 < x1 ? -span : span);
    const long y = y1 + (y2 < y1 ? -span : span);
    Set((std::min)(x1,x), (std::min)(y1,y),
        (std::max)(x1,x), (std::max)(y1,y));
}
