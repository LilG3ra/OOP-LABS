#include "LineShape.h"
#include <algorithm>
#include <cstdlib>

void LineShape::Show(HDC hdc, bool /*outline*/) {
    MoveToEx(hdc, xs1, ys1, nullptr);
    LineTo(hdc, xs2, ys2);
}

Shape* LineShape::Clone() const {
    return new LineShape(*this);
}
