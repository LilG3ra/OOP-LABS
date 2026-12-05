#include "EllipseShape.h"
#include <algorithm>
#include <cstdlib>

void EllipseShape::SetDrag(long x1, long y1, long x2, long y2) {
    const long dx = std::labs(x2 - x1), dy = std::labs(y2 - y1);
    Set(x1 - dx, y1 - dy, x1 + dx, y1 + dy);
}

void EllipseShape::Show(HDC hdc, bool outline) {
    HBRUSH fill = outline ? nullptr : CreateSolidBrush(RGB(144, 238, 144));
    HGDIOBJ old = SelectObject(hdc, fill ?
        static_cast<HGDIOBJ>(fill) : GetStockObject(NULL_BRUSH));
    Ellipse(hdc, (std::min)(xs1, xs2), (std::min)(ys1, ys2),
            (std::max)(xs1, xs2), (std::max)(ys1, ys2));
    SelectObject(hdc, old);
    if (fill) DeleteObject(fill);
}

Shape* EllipseShape::Clone() const {
    return new EllipseShape(*this);
}

const wchar_t* EllipseShape::GetName() const {
    return L"Еліпс";
}
