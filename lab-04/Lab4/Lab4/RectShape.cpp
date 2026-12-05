#include "RectShape.h"
#include <algorithm>
#include <cstdlib>

void RectShape::Show(HDC hdc, bool /*outline*/) {
    HGDIOBJ old = SelectObject(hdc, GetStockObject(NULL_BRUSH));
    Rectangle(hdc, (std::min)(xs1, xs2), (std::min)(ys1, ys2),
              (std::max)(xs1, xs2), (std::max)(ys1, ys2));
    SelectObject(hdc, old);
}

Shape* RectShape::Clone() const {
    return new RectShape(*this);
}
