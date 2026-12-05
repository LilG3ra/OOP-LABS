#pragma once
#include "Shape.h"

class RectShape : virtual public Shape {
public:
    void Show(HDC hdc, bool outline = false) override;
    Shape* Clone() const override;
};
