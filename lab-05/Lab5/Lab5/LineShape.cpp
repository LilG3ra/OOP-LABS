#include "LineShape.h"
#include <algorithm>
#include <cstdlib>

void LineShape::Show(HDC hdc, bool /* контур */) {
    MoveToEx(hdc, xs1, ys1, nullptr);
    LineTo(hdc, xs2, ys2);
}

Shape* LineShape::Clone() const {
    return new LineShape(*this);
}

const wchar_t* LineShape::GetName() const {
    return L"Лінія";
}
