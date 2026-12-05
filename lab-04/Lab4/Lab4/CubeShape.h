#pragma once
#include "LineShape.h"
#include "RectShape.h"

class CubeShape : public LineShape, public RectShape {
public:
    void Show(HDC hdc, bool outline = false) override;
    Shape* Clone() const override;
};
