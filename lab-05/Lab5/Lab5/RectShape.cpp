#include "RectShape.h"
#include <algorithm>
#include <cstdlib>

void RectShape::Show(HDC hdc, bool /* контур */) {
    HGDIOBJ old = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, (std::min)(xs1, xs2), (std::min)(ys1, ys2),
              (std::max)(xs1, xs2), (std::max)(ys1, ys2));
    SelectObject(hdc, old);
}

Shape* RectShape::Clone() const {
    return new RectShape(*this);
}

const wchar_t* RectShape::GetName() const {
    return L"Прямокутник";
}

void RectShape::SetDrag(long x1, long y1, long x2, long y2) {
    Set((std::min)(x1,x2), (std::min)(y1,y2),
        (std::max)(x1,x2), (std::max)(y1,y2));
}
