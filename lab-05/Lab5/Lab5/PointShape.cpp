#include "PointShape.h"
#include <algorithm>
#include <cstdlib>

void PointShape::Show(HDC hdc, bool outline) {
    if (outline) {
        MoveToEx(hdc, xs1 - 3, ys1, nullptr);
        LineTo(hdc, xs1 + 4, ys1);
        MoveToEx(hdc, xs1, ys1 - 3, nullptr);
        LineTo(hdc, xs1, ys1 + 4);
    } else {
        SetPixel(hdc, xs1, ys1, RGB(0, 0, 0));
    }
}

Shape* PointShape::Clone() const {
    return new PointShape(*this);
}

const wchar_t* PointShape::GetName() const {
    return L"Крапка";
}

void PointShape::SetDrag(long x1, long y1, long, long) {
    Set(x1, y1, x1, y1);
}
