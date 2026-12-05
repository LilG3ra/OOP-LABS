#include "LineOOShape.h"
#include <algorithm>
#include <cstdlib>
#include <cmath>

void LineOOShape::SetDrag(long x1, long y1, long x2, long y2) {
    Shape::SetDrag(x1, y1, x2, y2);
}

void LineOOShape::Show(HDC hdc, bool outline) {
    const long x1 = xs1, y1 = ys1, x2 = xs2, y2 = ys2;
    const long r = 8;
    const double dx = static_cast<double>(x2 - x1);
    const double dy = static_cast<double>(y2 - y1);
    const double length = std::hypot(dx, dy);
    if (length > 2 * r) {
        const long ox = std::lround(r * dx / length);
        const long oy = std::lround(r * dy / length);
        Set(x1 + ox, y1 + oy, x2 - ox, y2 - oy);
        LineShape::Show(hdc, outline);
    }
    Set(x1 - r, y1 - r, x1 + r, y1 + r);
    EllipseShape::Show(hdc, true);
    Set(x2 - r, y2 - r, x2 + r, y2 + r);
    EllipseShape::Show(hdc, true);
    Set(x1, y1, x2, y2);
}

Shape* LineOOShape::Clone() const {
    return new LineOOShape(*this);
}

const wchar_t* LineOOShape::GetName() const {
    return L"Лінія з кружечками";
}
