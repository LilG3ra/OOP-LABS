#pragma once
#include "LineShape.h"
#include "RectShape.h"

class CubeShape : public LineShape, public RectShape {
public:
    void SetDrag(long x1, long y1, long x2, long y2) override;
    void Show(HDC hdc, bool outline = false) override;
    Shape* Clone() const override;
    const wchar_t* GetName() const override;
};
